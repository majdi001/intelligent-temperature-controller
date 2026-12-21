#include <stdio.h>
#include "alerts.h"

AlertType alerts_check_temperature(float temperature,
                                   float minimum_threshold,
                                   float maximum_threshold)
{
    if (temperature < minimum_threshold) {
        return ALERT_TEMPERATURE_LOW;
    }
    if (temperature > maximum_threshold) {
        return ALERT_TEMPERATURE_HIGH;
    }
    return ALERT_NONE;
}

void alerts_print(AlertType alert, float temperature)
{
    switch (alert) {
    case ALERT_TEMPERATURE_LOW:
        printf("Alert: temperature too low (%.2f)\n", temperature);
        break;
    case ALERT_TEMPERATURE_HIGH:
        printf("Alert: temperature too high (%.2f)\n", temperature);
        break;
    case ALERT_NONE:
    default:
        printf("Temperature normal: %.2f\n", temperature);
        break;
    }
}
