#include "wifi_if_mgm.h"

ESP_EVENT_DEFINE_BASE(WIFI_MGM_EVENTS);

static char* TAG = "WIFI_CORE";

wifi_mgm_t mif_wifi =
{
    // Resoure Management
    .ptr =          NULL,
    .timer =        NULL,
    .task =         NULL,

    // Wifi Credential
    .vWifiSSID =    "",
    .vWifiPASS =    "",

    //Wifi Retry
    .vRetryCount =  0, 
    .vMaxRetry =    10,

    //wifi event
    .wifi_event=    WIFI_EVENT_STA_STOP,
    .vStatusWifi =  true,
};

/** @brief configure_wifi.
 * Function to configure Wi-Fi with SSID and password.
 */
static void configure_wifi(const char* ssid, const char* password)
{
    wifi_config_t wifi_config =
    {
        .sta =
        {
            .ssid = "",
            .password = "",
        },
    };
    strncpy((char *)wifi_config.sta.ssid, ssid, sizeof(wifi_config.sta.ssid));
    strncpy((char *)wifi_config.sta.password, password, sizeof(wifi_config.sta.password));
    esp_wifi_set_mode(WIFI_MODE_STA);
    esp_wifi_set_config(WIFI_IF_STA, &wifi_config);
}


/** @brief wifi_timer_callback.
 * Timer callback to monitor whether Wi-Fi Station is successfully connect to network within time.
 * If the timer expires without a connection, it assumes that the connection attempt has failed
 * and updates the Wi-Fi state accordingly.
 * */
static void wifi_timer_callback(TimerHandle_t xtimer)
{
    ESP_LOGI(TAG, "Timer trigger");
    if (mif_wifi.wifi_event== WIFI_EVENT_STA_START)
    {
        mif_wifi.wifi_event= WIFI_EVENT_STA_DISCONNECTED;

        ESP_LOGE(TAG, "Wi-Fi action timed out");
        zWifiRetry(&mif_wifi);
    }
}

/** @brief wifi_mgm_task.
 * Task to manage Wi-Fi connection. Include the following:
 * @li Start Wi-Fi
 * @li Stop Wi-Fi
 */
static void wifi_mgm_task(void *arg)
{
    bool bTaskComplete = false;     // To handle when task below has been completed to stop the loop.

    // ESP_LOGI(TAG, "Task Created");  // Testing

    while (!bTaskComplete)
    {
        if (!mif_wifi.vStatusWifi)  // Check if Wi-Fi is disabled
        {
            ESP_LOGW(TAG, "Wi-Fi is disabled, stopping task...");
            mif_wifi.wifi_event = WIFI_EVENT_STA_STOP;
        }

        switch (mif_wifi.wifi_event)
        {
            case WIFI_EVENT_STA_START:
                esp_wifi_start();
                esp_wifi_connect();
                xTimerStart(mif_wifi.timer, pdMS_TO_TICKS(5000));
                ESP_LOGI(TAG, "Attempting to connect to Wi-Fi...");
                vTaskDelay(pdMS_TO_TICKS(1000));
                bTaskComplete = true;
                esp_log_level_set("wifi", ESP_LOG_VERBOSE);
                break;
            
            case WIFI_EVENT_STA_STOP:
                esp_wifi_disconnect();
                esp_wifi_stop();
                // xTimerStart(mif_wifi.timer, pdMS_TO_TICKS(500));
                ESP_LOGI(TAG, "Wi-Fi Stopped");
                bTaskComplete = true;
                break;
            default:
                break;
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }

    // Clear task handle before delete.
    mif_wifi.task = NULL;
    ESP_LOGI(TAG, "Wi-Fi Management Task Completed, Self Delete");
    vTaskDelete(NULL);
}

/** @brief  ip_mgm_handler
 * Handle IP event. Include the following:
 * @li Event Station Got IP
 * @li Event Station Lost IP
 */
static void ip_mgm_handler(void* handler_args, esp_event_base_t base, int32_t id, void* event_data)
{
    if(base != IP_EVENT)
        return;
    
    if(id == IP_EVENT_STA_GOT_IP)
    {
        mif_wifi.wifi_event= WIFI_EVENT_STA_CONNECTED;
        if (mif_wifi.timer != NULL) 
        {
            // xTimerStop(mif_wifi.timer, 0);
            if (xTimerStop(mif_wifi.timer, portMAX_DELAY) == pdFAIL) 
            {
                ESP_LOGE(TAG, "Failed to stop Wi-Fi retry timer!");
            }
            else 
            {
                ESP_LOGI(TAG, "Wi-Fi timer stopped upon successful connection.");
            }
        }
        // Additional safeguard: Reset timer if it was running
        if (xTimerIsTimerActive(mif_wifi.timer)) 
        {
            xTimerStop(mif_wifi.timer, 0);
            ESP_LOGW(TAG, "Timer was still active, forced stop.");
        }
    }
    else if(id == IP_EVENT_STA_LOST_IP)
    {
        mif_wifi.wifi_event= WIFI_EVENT_STA_DISCONNECTED;
        xTimerStart(mif_wifi.timer, pdMS_TO_TICKS(500));
    }
}

/** @brief wifi_mgm_handler
 * Handle Wi-Fi event. Include the following:
 * @li WIFI_EVENT_STA_START
 * @li WIFI_EVENT_STA_STOP
 * @li WIFI_EVENT_STA_CONNECTED
 * @li WIFI_EVENT_STA_DISCONNECTED
 */
static void wifi_mgm_handler(void* handler_args, esp_event_base_t base, int32_t id, void* event_data)
{
    if(base != WIFI_EVENT)
        return;
    
    mif_wifi.wifi_event= id;
    switch (id)
    {
        case WIFI_EVENT_STA_START:
            ESP_LOGI(TAG, "Wi-Fi STARTING");
            break;

        case WIFI_EVENT_STA_CONNECTED:
            mif_wifi.vRetryCount = 0;
            ESP_LOGI(TAG, "Wi-Fi connected, waiting for IP");
            break;
            
        case WIFI_EVENT_STA_DISCONNECTED:
            if (!mif_wifi.vStatusWifi) // Do not retry if Wi-Fi is disabled
            {
                ESP_LOGW(TAG, "Wi-Fi is disabled, not retrying connection.");
                break;
            }
            ESP_LOGI(TAG, "Disconnected, Retrying to connect");
            zWifiRetry(&mif_wifi);
            break;
            
        default:
            break;
    }
}

/** @brief retry_wifi_connect.
 * Function to retry connecting Wi-Fi.
 */
static void retry_wifi_connect(uint8_t* retry_count, int max_retry)
{
    ESP_LOGW(TAG, "Retrying to connect to Wi-Fi...");
    ESP_LOGW(TAG, "Wi-Fi Retry Count = %d | Max Count = %d", *retry_count, max_retry);
    // esp_wifi_disconnect();
    // 5-second delay between retries
    vTaskDelay(pdMS_TO_TICKS(5000));
    // Retry new connection
    esp_wifi_connect();
    (*retry_count)++;
    return;
}

/** @brief zWifiInit
 * Initialize Wi-Fi network interface.
 */
esp_err_t zWifiInit(wifi_mgm_t* arg_if)
{
    ESP_LOGI(TAG, "Initiating Wi-Fi network interface");
    
    // Initialize TCP/IP stack
    esp_netif_init();
    // Create default event loop
    esp_event_loop_create_default();
    // Create default Wi-Fi station
    esp_netif_create_default_wifi_sta();
    // Handle IP_EVENT
    esp_event_handler_instance_register(IP_EVENT, ESP_EVENT_ANY_ID, ip_mgm_handler, NULL, NULL);
    // Handle WIFI_EVENT
    (esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID, wifi_mgm_handler, NULL, NULL));
    // Initialize Wi-Fi with default configuration
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);
    // Configure Wi-Fi
    configure_wifi(arg_if->vWifiSSID, arg_if->vWifiPASS);
    // Set the initial state to WIFI_EVENT_STA_START
    mif_wifi.wifi_event= WIFI_EVENT_STA_START;
    ESP_LOGI(TAG, "Initiated Wi-Fi network interface");

    return ESP_OK;
}

/** @brief zWifiDeinit
 * Deinitialize Wi-Fi network interface.
 */
esp_err_t zWifiDeinit(wifi_mgm_t* arg_if)
{
    zWifiInit(arg_if);
    ESP_LOGI(TAG, "De-initialized Wi-Fi network interface");
    return ESP_OK;
}

/** @brief zWifiStart
 * Start Wi-Fi network interface.
 */
esp_err_t zWifiStart(wifi_mgm_t* arg_if) 
{
    if (!arg_if->vStatusWifi)  // If Wi-Fi is disabled, return immediately
    {
        ESP_LOGW(TAG, "Wi-Fi is disabled, not starting.");
        return ESP_OK;
    }

    // Create a timer for Wi-Fi management
    if(mif_wifi.timer == NULL)
    {
        mif_wifi.timer = xTimerCreate("wifi_timer", pdMS_TO_TICKS(5 * 1000), pdFALSE, NULL, wifi_timer_callback);
    }
    // Create a task for Connection Management
    if(mif_wifi.task == NULL)
    {
        xTaskCreate(wifi_mgm_task, "wifi_mgm_task", 3072, NULL, tskIDLE_PRIORITY + 16, &mif_wifi.task);
    }
    
    mif_wifi.wifi_event= WIFI_EVENT_STA_START;
    ESP_LOGI(TAG, "Starting WiFi connection");

    return ESP_OK;
}

/** @brief zWifiStop
 *  Stop Wi-Fi network interface.
 */
esp_err_t zWifiStop(wifi_mgm_t* arg_if)
{
    // ESP_LOGI(TAG, "Stop requested");  // Testing

    if(!arg_if->vStatusWifi || mif_wifi.wifi_event== WIFI_EVENT_STA_STOP)
    {
        ESP_LOGE(TAG, "Wi-Fi is not initialized or enabled");
        return ESP_OK;
    }
    if(mif_wifi.task == NULL)
    {
        ESP_LOGI(TAG, "Creating new WiFi management task");
        xTaskCreate(wifi_mgm_task, "wifi_mgm_task", 3072, NULL, tskIDLE_PRIORITY + 16, &mif_wifi.task);
    }

    mif_wifi.vStatusWifi = false; // Ensure Wi-Fi is marked as disabled
    mif_wifi.wifi_event = WIFI_EVENT_STA_STOP;
    ESP_LOGI(TAG, "Stopping WiFi connection");

    return ESP_OK;
}

/** @brief zWifiRetry
 *  Function to Handle Retry Connect when Wi-Fi is disconnect.
 *  This function will retry to connect every 5 seconds interval for 10 times before it reaches maximum count and stop.
 */
esp_err_t zWifiRetry(wifi_mgm_t *arg_if)
{
    // Only check if WiFi is explicitly stopped
    if(mif_wifi.wifi_event== WIFI_EVENT_STA_STOP)
    {
        ESP_LOGE(TAG, "Wi-Fi is stopped. Unable to Retry.");
        return ESP_OK;
    }
    if(mif_wifi.vRetryCount <= mif_wifi.vMaxRetry)
    {
        retry_wifi_connect(&mif_wifi.vRetryCount, mif_wifi.vMaxRetry);
    }
    else
    {
        ESP_LOGE(TAG, "Max retry Count Reached. Stopping Wi-Fi");
        zWifiStop(arg_if);
        mif_wifi.vRetryCount = 0;
    }  
    return ESP_OK; 
}

int zWifiDisplayRssi(void)
{
    wifi_ap_record_t ap_info;
    
    if(esp_wifi_sta_get_ap_info(&ap_info) != ESP_OK)
    {
        ESP_LOGE(TAG, "Failed to get AP info");
    }
    ESP_LOGI(TAG, "Wi-Fi RSSI %d dBm", ap_info.rssi);
    
    return ap_info.rssi;
}