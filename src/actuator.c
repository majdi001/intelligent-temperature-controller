#include <stdio.h>
#include "actuator.h"

ActuatorState actuator_control(float temperature,
                               float minimum_threshold,
                               float maximum_threshold)
{
    if (temperature < minimum_threshold) {
        return HEATING_ON;
    }

    if (temperature > maximum_threshold) {
        return COOLING_ON;
    }

    return ACTUATOR_OFF;
}

void actuator_print(ActuatorState state)
{
    switch (state) {
        case HEATING_ON:
            printf("Automatic action: HEATING ON\n");
            break;

        case COOLING_ON:
            printf("Automatic action: COOLING ON\n");
            break;

        case ACTUATOR_OFF:
            printf("Automatic action: HEATING/COOLING OFF\n");
            break;
    }
}