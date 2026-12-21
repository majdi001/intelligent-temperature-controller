#include <stdio.h>
#include "decision.h"

int main()
{
    Configuration config;

    config.seuil_min = 10.0;
    config.seuil_max = 30.0;

    float temperatures[] = {5.0, 10.0, 20.0, 30.0, 35.0};

    for (int i = 0; i < 5; i++) {
        TemperatureStatus status =
            analyser_temperature(temperatures[i], config);

        printf("Temperature: %.2f C -> ", temperatures[i]);

        switch (status) {
            case TEMP_LOW:
                printf("TOO LOW\n");
                break;

            case TEMP_NORMAL:
                printf("NORMAL\n");
                break;

            case TEMP_HIGH:
                printf("TOO HIGH\n");
                break;
        }
    }

    return 0;
}