#include <stdio.h>
#include <stddef.h>
#include "statistics.h"

void statistics_initialize(Statistics *statistics)
{
    if (statistics == NULL) {
        return;
    }

    statistics->measurement_count = 0;
    statistics->minimum = 0.0f;
    statistics->maximum = 0.0f;
    statistics->average = 0.0f;

    statistics->level1_count = 0;
    statistics->level2_count = 0;
    statistics->level3_count = 0;

    statistics->low_alert_count = 0;
    statistics->high_alert_count = 0;

    statistics->alert_duration_seconds = 0;
}

void statistics_add_measurement(Statistics *statistics, float temperature)
{
    if (statistics == NULL) {
        return;
    }

    if (statistics->measurement_count == 0) {
        statistics->minimum = temperature;
        statistics->maximum = temperature;
        statistics->average = temperature;
    }
    else {
        if (temperature < statistics->minimum) {
            statistics->minimum = temperature;
        }

        if (temperature > statistics->maximum) {
            statistics->maximum = temperature;
        }

        statistics->average =
            ((statistics->average * statistics->measurement_count) + temperature) /
            (statistics->measurement_count + 1);
    }

    statistics->measurement_count++;
}

void statistics_add_alert(
    Statistics *statistics,
    Alert alert,
    int interval_seconds)
{
    if (statistics == NULL || alert.type == ALERT_NONE) {
        return;
    }

    if (alert.level == ALERT_LEVEL_1) {
        statistics->level1_count++;
    }
    else if (alert.level == ALERT_LEVEL_2) {
        statistics->level2_count++;
    }
    else if (alert.level == ALERT_LEVEL_3) {
        statistics->level3_count++;
    }

    if (alert.type == ALERT_TEMPERATURE_LOW) {
        statistics->low_alert_count++;
    }
    else if (alert.type == ALERT_TEMPERATURE_HIGH) {
        statistics->high_alert_count++;
    }

    statistics->alert_duration_seconds += interval_seconds;
}

void statistics_print(const Statistics *statistics)
{
    if (statistics == NULL) {
        return;
    }

    printf("Measurements: %d\n", statistics->measurement_count);
    printf("Minimum temperature: %.2f C\n", statistics->minimum);
    printf("Maximum temperature: %.2f C\n", statistics->maximum);
    printf("Average temperature: %.2f C\n", statistics->average);
}
