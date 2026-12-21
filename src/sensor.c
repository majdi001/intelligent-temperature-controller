#include <stdlib.h>
#include "sensor.h"

#define SENSOR_MINIMUM_TEMPERATURE 5.0f
#define SENSOR_MAXIMUM_TEMPERATURE 40.0f
#define SENSOR_INITIAL_TEMPERATURE 20.0f

static float current_temperature = SENSOR_INITIAL_TEMPERATURE;

void sensor_initialize(unsigned int seed)
{
    srand(seed);
    current_temperature = SENSOR_INITIAL_TEMPERATURE;
}

float sensor_read_temperature(void)
{
    int change = (rand() % 7) - 3;
    float next_temperature = current_temperature + (change * 0.5f);

    if (next_temperature < SENSOR_MINIMUM_TEMPERATURE) {
        next_temperature = SENSOR_MINIMUM_TEMPERATURE;
    } else if (next_temperature > SENSOR_MAXIMUM_TEMPERATURE) {
        next_temperature = SENSOR_MAXIMUM_TEMPERATURE;
    }

    current_temperature = next_temperature;
    return current_temperature;
}
