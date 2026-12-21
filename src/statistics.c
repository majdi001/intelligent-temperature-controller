#include <stdio.h>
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
    } else {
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

void statistics_print(const Statistics *statistics)
{
    if (statistics == NULL) {
        return;
    }

    printf("Measurements: %d\n", statistics->measurement_count);
    printf("Minimum: %.2f\n", statistics->minimum);
    printf("Maximum: %.2f\n", statistics->maximum);
    printf("Average: %.2f\n", statistics->average);
}
