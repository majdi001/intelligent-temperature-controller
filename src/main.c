#include <stdio.h>
#include "config.h"

int main()
{
    Configuration config;

    if (charger_config("data/config.txt", &config))
    {
        printf("\nConfiguration loaded successfully!\n");

        printf("Minimum temperature: %.2f\n", config.seuil_min);
        printf("Maximum temperature: %.2f\n", config.seuil_max);
        printf("Measurement interval: %d seconds\n",
               config.intervalle_mesure);
    }
    else
    {
        printf("Failed to load configuration.\n");
    }

    return 0;
}