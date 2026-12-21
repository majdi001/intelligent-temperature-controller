#include <stdio.h>
#include "decision.h"
#include "logger.h"

int main()
{
    Configuration config;

    config.seuil_min = 10.0;
    config.seuil_max = 30.0;

    float temperatures[] = {5.0, 20.0, 35.0};

    for (int i = 0; i < 3; i++) {

        TemperatureStatus status =
            analyser_temperature(temperatures[i], config);

        if (enregistrer_mesure("data/temperature_log.txt",
                               temperatures[i], status)) {
            printf("Measurement saved successfully: %.2f C\n",
                   temperatures[i]);
        } else {
            printf("Error saving measurement.\n");
        }
    }

    return 0;
}