#ifndef STATISTICS_H
#define STATISTICS_H

typedef struct {
    int measurement_count;
    float minimum;
    float maximum;
    float average;
} Statistics;

void statistics_initialize(Statistics *statistics);
void statistics_add_measurement(Statistics *statistics, float temperature);
void statistics_print(const Statistics *statistics);

#endif
