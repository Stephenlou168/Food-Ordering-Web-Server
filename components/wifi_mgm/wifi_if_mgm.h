#ifndef WIFI_IF_MGM_H
#define WIFI_IF_MGM_H
#include "project_common.h"
#include "esp_wifi.h"
#include "esp_netif.h"

#define WIFI_IF_MAX_RETRY 10
#define WIFI_MGM_WAIT 10000

//macro handle string assignment 
#define MAX_STR_LENGH 50
#define SET_STR_VALUE(field, value) strncpy((char *)(field), value, sizeof(field) - 1);

//network mgm error event 
ESP_EVENT_DECLARE_BASE(WIFI_MGM_EVENTS);

enum{
    WIFI_MGM_START_ER,
    WIFI_MGM_STOP_ER,
    WIFI_MGM_START_SUC,
    WIFI_MGM_STOP_SUC,
    WIFI_MGM_OPER_ERR,
};

typedef struct
{
    esp_netif_t *ptr;
    EventGroupHandle_t evg;
    TimerHandle_t timer;
    TaskHandle_t task;
    wifi_event_t wifi_event;

    char vWifiSSID[MAX_STR_LENGH];
    char vWifiPASS[MAX_STR_LENGH];

    uint8_t vRetryCount;        
    uint8_t vMaxRetry;  

    bool vStatusWifi;
} wifi_mgm_t;

// extern wifi_mgm_t mif_wifi;



esp_err_t zWifiInit(wifi_mgm_t* arg_if);
esp_err_t zWifiDeinit(wifi_mgm_t* arg_if);
esp_err_t zWifiStart(wifi_mgm_t* arg_if);
esp_err_t zWifiStop(wifi_mgm_t* arg_if);
esp_err_t zWifiRetry(wifi_mgm_t *arg_if);
int zWifiDisplayRssi(void);


/**
 * @brief Wi-Fi Library
 * To use Wi-Fi libary, user need to:
 * @def wifi_mgm_t wifi_config to confiure Wi-Fi and Password.
 * @def zWifiInit(&wifi_config);
 * @def zWifiStart(&wifi_config);
 */

#endif