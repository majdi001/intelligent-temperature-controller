#ifndef ALERTS_H
#define ALERTS_H

/* Alert type */
typedef enum {
    ALERT_NONE,
    ALERT_TEMPERATURE_LOW,
    ALERT_TEMPERATURE_HIGH
} AlertType;

/* Alert severity */
typedef enum {
    ALERT_LEVEL_NONE,
    ALERT_LEVEL_1,
    ALERT_LEVEL_2,
    ALERT_LEVEL_3
} AlertLevel;

/* Alert information */
typedef struct {
    AlertType type;
    AlertLevel level;
} Alert;

/* Consecutive alert monitoring */
typedef struct {
    int consecutive_count;
    AlertType previous_type;
} AlertMonitor;

/* Initialize alert monitoring */
void alerts_initialize(AlertMonitor *monitor);

/* Analyze temperature and detect alert severity */
Alert alerts_check_temperature(float temperature,
                               float minimum_threshold,
                               float maximum_threshold,
                               AlertMonitor *monitor);

/* Display alert */
void alerts_print(Alert alert, float temperature);

#endif
