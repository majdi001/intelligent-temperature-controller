#include <stdio.h>
#include "alerts.h"

#define REQUIRED_CONSECUTIVE_MEASUREMENTS 2

void alerts_initialize(AlertMonitor *monitor)
{
    if (monitor == NULL) {
        return;
    }

    monitor->consecutive_count = 0;
    monitor->previous_type = ALERT_NONE;
}

Alert alerts_check_temperature(float temperature,
                               float minimum_threshold,
                               float maximum_threshold,
                               AlertMonitor *monitor)
{
    Alert alert;

    alert.type = ALERT_NONE;
    alert.level = ALERT_LEVEL_NONE;

    if (monitor == NULL) {
        return alert;
    }

    AlertType current_type = ALERT_NONE;
    float difference = 0.0f;

    if (temperature < minimum_threshold) {
        current_type = ALERT_TEMPERATURE_LOW;
        difference = minimum_threshold - temperature;
    }
    else if (temperature > maximum_threshold) {
        current_type = ALERT_TEMPERATURE_HIGH;
        difference = temperature - maximum_threshold;
    }

    /* Reset counter when temperature returns to normal */
    if (current_type == ALERT_NONE) {
        monitor->consecutive_count = 0;
        monitor->previous_type = ALERT_NONE;
        return alert;
    }

    /* Count consecutive abnormal measurements */
    if (current_type == monitor->previous_type) {
        monitor->consecutive_count++;
    }
    else {
        monitor->consecutive_count = 1;
        monitor->previous_type = current_type;
    }

    /* Wait for two consecutive abnormal measurements */
    if (monitor->consecutive_count < REQUIRED_CONSECUTIVE_MEASUREMENTS) {
        return alert;
    }

    alert.type = current_type;

    if (difference <= 2.0f) {
        alert.level = ALERT_LEVEL_1;
    }
    else if (difference <= 5.0f) {
        alert.level = ALERT_LEVEL_2;
    }
    else {
        alert.level = ALERT_LEVEL_3;
    }

    return alert;
}

void alerts_print(Alert alert, float temperature)
{
    if (alert.type == ALERT_NONE) {
        printf("Temperature normal or waiting for confirmation: %.2f C\n",
               temperature);
        return;
    }

    if (alert.type == ALERT_TEMPERATURE_LOW) {
        printf("Temperature too LOW: %.2f C | ", temperature);
    }
    else {
        printf("Temperature too HIGH: %.2f C | ", temperature);
    }

    switch (alert.level) {
        case ALERT_LEVEL_1:
            printf("LEVEL 1 - WARNING\n");
            break;

        case ALERT_LEVEL_2:
            printf("LEVEL 2 - MODERATE ALERT\n");
            break;

        case ALERT_LEVEL_3:
            printf("LEVEL 3 - CRITICAL ALERT\n");
            break;

        default:
            printf("UNKNOWN ALERT\n");
            break;
    }
}
