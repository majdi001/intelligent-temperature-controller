#include "decision.h"

TemperatureStatus analyser_temperature(float temperature, Configuration config)
{
    if (temperature < config.seuil_min) {
        return TEMP_LOW;
    }

    if (temperature > config.seuil_max) {
        return TEMP_HIGH;
    }

    return TEMP_NORMAL;
}
