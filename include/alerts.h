#ifndef ALERTS_H
#define ALERTS_H

typedef enum {
    ALERT_NONE,
    ALERT_TEMPERATURE_LOW,
    ALERT_TEMPERATURE_HIGH
} AlertType;

AlertType alerts_check_temperature(float temperature,
                                   float minimum_threshold,
                                   float maximum_threshold);
void alerts_print(AlertType alert, float temperature);

#endif
