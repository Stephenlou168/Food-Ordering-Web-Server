#ifndef APP_MAIN_MANAGE_H
#define APP_MAIN_MANAGE_H

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"
#include "esp_timer.h"
#include "nvs_flash.h"
#include "esp_netif.h"
#include "esp_event.h"
#include "esp_http_server.h"
#include "cJSON.h"

#include "project_common.h"
#include "wifi_if_mgm.h"

/* ─── Config ───────────────────────────────────────────────────────────── */
#define WIFI_SSID        "STEPHEN_PC"
#define WIFI_PASS        "oyluymor"
#define MAX_POST_BODY    256

extern const uint8_t index_html_start[] asm("_binary_index_html_start");
extern const uint8_t index_html_end[]   asm("_binary_index_html_end");

// Map URI path → embedded binary symbol
typedef struct {
    const char *uri;
    const uint8_t *start;
    const uint8_t *end;
} img_entry_t;

extern const uint8_t beef_salad_start[]             asm("_binary_Beef_salad_png_start");
extern const uint8_t beef_salad_end[]               asm("_binary_Beef_salad_png_end");

extern const uint8_t fish_amok_start[]              asm("_binary_fish_amok_png_start");
extern const uint8_t fish_amok_end[]                asm("_binary_fish_amok_png_end");

extern const uint8_t fried_chicken_rice_start[]     asm("_binary_Fried_Chicken_Rice_png_start");
extern const uint8_t fried_chicken_rice_end[]       asm("_binary_Fried_Chicken_Rice_png_end");

extern const uint8_t fried_crab_start[]             asm("_binary_Fried_Crab_png_start");
extern const uint8_t fried_crab_end[]               asm("_binary_Fried_Crab_png_end");

extern const uint8_t grill_squid_start[]            asm("_binary_grill_squid_png_start");
extern const uint8_t grill_squid_end[]              asm("_binary_grill_squid_png_end");

extern const uint8_t kuy_teav_start[]               asm("_binary_Kuy_Teav_png_start");
extern const uint8_t kuy_teav_end[]                 asm("_binary_Kuy_Teav_png_end");

extern const uint8_t lot_cha_start[]                asm("_binary_lot_cha_png_start");
extern const uint8_t lot_cha_end[]                  asm("_binary_lot_cha_png_end");

extern const uint8_t nom_ormsom_start[]             asm("_binary_nom_ormsom_png_start");
extern const uint8_t nom_ormsom_end[]               asm("_binary_nom_ormsom_png_end");

extern const uint8_t papaya_salad_start[]           asm("_binary_papaya_salad_png_start");
extern const uint8_t papaya_salad_end[]             asm("_binary_papaya_salad_png_end");

extern const uint8_t sach_ko_ang_start[]            asm("_binary_Sach_Ko_Ang_png_start");
extern const uint8_t sach_ko_ang_end[]              asm("_binary_Sach_Ko_Ang_png_end");


const img_entry_t images[] = 
{
    { "/img_html/Beef_salad.png",        beef_salad_start,        beef_salad_end },
    { "/img_html/fish_amok.png",         fish_amok_start,         fish_amok_end },
    { "/img_html/Fried_Chicken_Rice.png",fried_chicken_rice_start,fried_chicken_rice_end},
    { "/img_html/Fried_Crab.png",        fried_crab_start,        fried_crab_end},
    { "/img_html/grill_squid.png",       grill_squid_start,       grill_squid_end},
    { "/img_html/Kuy_Teav.png",           kuy_teav_start,          kuy_teav_end},
    { "/img_html/lot_cha.png",            lot_cha_start,           lot_cha_end},
    { "/img_html/nom_ormsom.png",         nom_ormsom_start,        nom_ormsom_end},
    { "/img_html/papaya_salad.png",       papaya_salad_start,      papaya_salad_end},
    { "/img_html/Sach_Ko_Ang.png",        sach_ko_ang_start,       sach_ko_ang_end}
};

#endif