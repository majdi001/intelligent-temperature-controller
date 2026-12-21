#ifndef ACTUATOR_H
#define ACTUATOR_H

typedef enum {
    ACTUATOR_OFF,
    HEATING_ON,
    COOLING_ON
} ActuatorState;

ActuatorState actuator_control(float temperature,
                               float minimum_threshold,
                               float maximum_threshold);

void actuator_print(ActuatorState state);

#endif