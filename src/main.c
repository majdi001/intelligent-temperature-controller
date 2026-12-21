#include <stdio.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#include "config.h"
#include "sensor.h"
#include "decision.h"
#include "logger.h"
#include "alerts.h"
#include "statistics.h"

int main(void)
{
    Configuration config;
    Statistics statistics;

    /* 1. Load configuration */
    if (!charger_config("data/config.txt", &config)) {
        printf("Failed to load configuration.\n");
        return 1;
    }

    printf("====================================\n");
    printf("   INTELLIGENT TEMPERATURE CONTROLLER\n");
    printf("====================================\n");

    printf("Minimum threshold: %.2f C\n", config.seuil_min);
    printf("Maximum threshold: %.2f C\n", config.seuil_max);
    printf("Measurement interval: %d seconds\n\n",
           config.intervalle_mesure);

    /* 2. Initialize modules */
    sensor_initialize((unsigned int)time(NULL));
    statistics_initialize(&statistics);

    printf("System initialized successfully!\n");
    printf("Starting temperature monitoring...\n\n");

    /* 3. Continuous monitoring */
    while (1) {

        /* Read temperature */
        float temperature = sensor_read_temperature();

        /* Analyze temperature */
        TemperatureStatus status =
            analyser_temperature(temperature, config);

        /* Check alerts */
        AlertType alert =
            alerts_check_temperature(
                temperature,
                config.seuil_min,
                config.seuil_max
            );

        /* Display alert */
        alerts_print(alert, temperature);

        /* Save measurement */
        if (!enregistrer_mesure(
                "data/temperature_log.txt",
                temperature,
                status)) {
            printf("Warning: failed to save measurement.\n");
        }

        /* Update statistics */
        statistics_add_measurement(&statistics, temperature);
        if (statistics.measurement_count % 5 == 0) {
    printf("\n========== TEMPERATURE STATISTICS ==========\n");
    statistics_print(&statistics);
    printf("============================================\n\n");
}

        printf("Measurement recorded successfully.\n");
        printf("------------------------------------\n");

        /* Wait for configured interval */
#ifdef _WIN32
        Sleep((DWORD)config.intervalle_mesure * 1000);
#else
        sleep((unsigned int)config.intervalle_mesure);
#endif
    }

    return 0;
}
