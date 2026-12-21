#ifndef DECISION_H
#define DECISION_H

#include "config.h"

typedef enum {
    TEMP_LOW,
    TEMP_NORMAL,
    TEMP_HIGH
} TemperatureStatus;

TemperatureStatus analyser_temperature(float temperature, Configuration config);

#endif
