#include <assert.h>
#include <math.h>
#include <stdio.h>

#include "alerts.h"
#include "sensor.h"
#include "statistics.h"

static void test_sensor_values_are_in_range(void)
{
    int i;

    sensor_initialize(1234u);
    for (i = 0; i < 100; i++) {
        float temperature = sensor_read_temperature();
        assert(temperature >= 5.0f);
        assert(temperature <= 40.0f);
    }
}

static void test_statistics(void)
{
    Statistics statistics;

    statistics_initialize(&statistics);
    statistics_add_measurement(&statistics, 20.0f);
    statistics_add_measurement(&statistics, 10.0f);
    statistics_add_measurement(&statistics, 30.0f);

    assert(statistics.measurement_count == 3);
    assert(fabsf(statistics.minimum - 10.0f) < 0.001f);
    assert(fabsf(statistics.maximum - 30.0f) < 0.001f);
    assert(fabsf(statistics.average - 20.0f) < 0.001f);
}

static void test_alerts(void)
{
    assert(alerts_check_temperature(20.0f, 10.0f, 30.0f) == ALERT_NONE);
    assert(alerts_check_temperature(10.0f, 10.0f, 30.0f) == ALERT_NONE);
    assert(alerts_check_temperature(9.9f, 10.0f, 30.0f) == ALERT_TEMPERATURE_LOW);
    assert(alerts_check_temperature(30.1f, 10.0f, 30.0f) == ALERT_TEMPERATURE_HIGH);
}

int main(void)
{
    test_sensor_values_are_in_range();
    test_statistics();
    test_alerts();
    puts("All module tests passed.");
    return 0;
}
