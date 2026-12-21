#include <stdio.h>
#include <time.h>
#include <signal.h>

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
#include "actuator.h"

volatile sig_atomic_t stop_monitoring = 0;

/* Handle Ctrl+C */
void handle_interrupt(int signal_number)
{
    (void)signal_number;
    stop_monitoring = 1;
}

/* Generate daily report */
void generate_daily_report(const Statistics *statistics)
{
    FILE *file = fopen("rapport_journalier.txt", "w");

    if (file == NULL) {
        printf("Error: unable to generate daily report.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm *current_date = localtime(&now);

    fprintf(file, "========================================\n");
    fprintf(file, "       DAILY TEMPERATURE REPORT\n");
    fprintf(file, "========================================\n\n");

    if (current_date != NULL) {
        fprintf(file, "Date: %02d/%02d/%04d\n\n",
                current_date->tm_mday,
                current_date->tm_mon + 1,
                current_date->tm_year + 1900);
    }

    fprintf(file, "TEMPERATURE STATISTICS\n");
    fprintf(file, "----------------------\n");

    fprintf(file, "Total measurements: %d\n",
            statistics->measurement_count);

    fprintf(file, "Minimum temperature: %.2f C\n",
            statistics->minimum);

    fprintf(file, "Maximum temperature: %.2f C\n",
            statistics->maximum);

    fprintf(file, "Average temperature: %.2f C\n\n",
            statistics->average);

    fprintf(file, "ALERT STATISTICS\n");
    fprintf(file, "----------------\n");

    fprintf(file, "Level 1 alerts: %d\n",
            statistics->level1_count);

    fprintf(file, "Level 2 alerts: %d\n",
            statistics->level2_count);

    fprintf(file, "Level 3 alerts: %d\n",
            statistics->level3_count);

    fprintf(file, "Low temperature alerts: %d\n",
            statistics->low_alert_count);

    fprintf(file, "High temperature alerts: %d\n\n",
            statistics->high_alert_count);

    fprintf(file, "ALERT DURATION\n");
    fprintf(file, "--------------\n");

    fprintf(file, "Total duration: %d seconds\n",
            statistics->alert_duration_seconds);

    fprintf(file, "========================================\n");
    fprintf(file, "          END OF DAILY REPORT\n");
    fprintf(file, "========================================\n");

    fclose(file);

    printf("\nDaily report generated successfully!\n");
    printf("File: rapport_journalier.txt\n");
}

int main(void)
{
    Configuration config;
    Statistics statistics;
    AlertMonitor alert_monitor;

    /* Register Ctrl+C handler */
    signal(SIGINT, handle_interrupt);

    /* Load configuration */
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

    /* Initialize modules */
    sensor_initialize((unsigned int)time(NULL));
    statistics_initialize(&statistics);
    alerts_initialize(&alert_monitor);

    printf("System initialized successfully!\n");
    printf("Starting temperature monitoring...\n\n");

    /* Continuous monitoring */
    while (!stop_monitoring) {

        /* Read temperature */
        float temperature = sensor_read_temperature();

        /* Analyze temperature */
        TemperatureStatus status =
            analyser_temperature(temperature, config);

        /* Check alerts */
        Alert alert = alerts_check_temperature(
            temperature,
            config.seuil_min,
            config.seuil_max,
            &alert_monitor
        );

        /* Update alert statistics */
        statistics_add_alert(
            &statistics,
            alert,
            config.intervalle_mesure
        );

        /* Display alert */
        alerts_print(alert, temperature);

        /* Automatic heating/cooling */
        ActuatorState actuator_state = actuator_control(
            temperature,
            config.seuil_min,
            config.seuil_max
        );

        actuator_print(actuator_state);

        /* Save measurement */
        if (!enregistrer_mesure(
                "data/temperature_log.txt",
                temperature,
                status)) {
            printf("Warning: failed to save measurement.\n");
        }

        /* Update temperature statistics */
        statistics_add_measurement(&statistics, temperature);

        /* Display statistics every 5 measurements */
        if (statistics.measurement_count % 5 == 0) {
            printf("\n========== TEMPERATURE STATISTICS ==========\n");

            statistics_print(&statistics);

            printf("============================================\n\n");
        }

        printf("Measurement recorded successfully.\n");
        printf("------------------------------------\n");

        /* Wait for configured interval */
#ifdef _WIN32
        {
            int elapsed = 0;
            int total = config.intervalle_mesure * 10;

            while (elapsed < total && !stop_monitoring) {
                Sleep(100);
                elapsed++;
            }
        }
#else
        {
            int elapsed = 0;

            while (elapsed < config.intervalle_mesure &&
                   !stop_monitoring) {
                sleep(1);
                elapsed++;
            }
        }
#endif
    }

    /* Generate report when monitoring stops */
    printf("\nStopping temperature monitoring...\n");

    statistics_print(&statistics);

    generate_daily_report(&statistics);

    printf("System stopped successfully.\n");

    return 0;
}
