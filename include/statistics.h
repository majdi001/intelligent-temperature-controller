#ifndef STATISTICS_H
#define STATISTICS_H

#include "alerts.h"

typedef struct {
    int measurement_count;

    float minimum;
    float maximum;
    float average;

    int level1_count;
    int level2_count;
    int level3_count;

    int low_alert_count;
    int high_alert_count;

    int alert_duration_seconds;

} Statistics;

void statistics_initialize(Statistics *statistics);

void statistics_add_measurement(
    Statistics *statistics,
    float temperature
);

void statistics_add_alert(
    Statistics *statistics,
    Alert alert,
    int interval_seconds
);

void statistics_print(const Statistics *statistics);

#endif
