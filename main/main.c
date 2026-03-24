#include "app_main_manage.h"

static const char *TAG      = "http-server";
static const char *WIFI_TAG = "WiFi";

static esp_err_t img_get_handler(httpd_req_t *req)
{
    for (int i = 0; i < sizeof(images)/sizeof(images[0]); i++) 
    {
        if (strcmp(req->uri, images[i].uri) == 0) 
        {
            httpd_resp_set_type(req, "image/png");
            httpd_resp_send(req, (const char *)images[i].start, images[i].end - images[i].start);
            return ESP_OK;
        }
    }
    httpd_resp_send_404(req);
    return ESP_FAIL;
}

wifi_mgm_t wifi_config = {
    .vWifiSSID   = WIFI_SSID,
    .vWifiPASS   = WIFI_PASS,
    .vStatusWifi = true,
};

static void wifi_event_handler(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED)
    {
        ESP_LOGE(WIFI_TAG, "Disconnected, reconnecting...");
        wifi_config.vStatusWifi = false;
    }
    else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP)
    {
        ip_event_got_ip_t *event = (ip_event_got_ip_t *)event_data;
        ESP_LOGI(WIFI_TAG, "Got IP: " IPSTR, IP2STR(&event->ip_info.ip));
        wifi_config.vStatusWifi = true;
    }
}

static void network_event_handler(void)
{
    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT,   ESP_EVENT_ANY_ID, &wifi_event_handler, NULL));
}

/*
 * GET
 */
static esp_err_t root_get_handler(httpd_req_t *req)
{
    const char *html = (const char *)index_html_start;
    size_t html_len = index_html_end - index_html_start;

    httpd_resp_set_type(req, "text/html");
    httpd_resp_send(req, html, html_len);

    return ESP_OK;
}

// GET  
// This handler request GET html and also serves image files.
static const httpd_uri_t uri_table[] = 
{
    { .uri = "/",     .method = HTTP_GET,  .handler = root_get_handler  },
    { .uri = "/img_html/*", .method = HTTP_GET, .handler = img_get_handler  }
};


// This function create and starts HTTP server task
static void http_server_task(void *arg)
{
    httpd_config_t  config = HTTPD_DEFAULT_CONFIG();
    config.uri_match_fn = httpd_uri_match_wildcard;
    httpd_handle_t  server = NULL;

    if (httpd_start(&server, &config) != ESP_OK)
    {
        ESP_LOGE(TAG, "Failed to start HTTP server");
        vTaskDelete(NULL);
        return;
    }

    for (int i = 0; i < sizeof(uri_table) / sizeof(uri_table[0]); i++)
    {
        httpd_register_uri_handler(server, &uri_table[i]);
    }

    ESP_LOGI(TAG, "HTTP server started on port %d", config.server_port);

    vTaskDelete(NULL);
}

void app_main(void)
{
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    ESP_ERROR_CHECK(err);

    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    network_event_handler();
    zWifiInit(&wifi_config);
    zWifiStart(&wifi_config);

    while (!wifi_config.vStatusWifi)
    {
        ESP_LOGI(TAG, "Waiting for WiFi...");
        vTaskDelay(pdMS_TO_TICKS(500));
    }

    xTaskCreate(http_server_task, "http_server", 4 * 1024, NULL, 2, NULL);

    vTaskDelete(NULL);
}