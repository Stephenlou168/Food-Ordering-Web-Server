#ifndef PROJECT_COMMON_H
#define PROJECT_COMMON_H


//general
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <inttypes.h>
#include <math.h>

//freeRTOS
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/timers.h"
#include "freertos/semphr.h"
#include <freertos/event_groups.h>

//esp framework
#include "esp_event.h"
#include "esp_log.h"
#include "esp_err.h"
#include "esp_system.h"

//project specific
#include "pin_mapping.h"

#endif