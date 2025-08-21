//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define TRUE 1
#define FALSE 0
#define MAX_SENSORS 10
#define MAX_SAMPLES 1000

typedef struct {
    int sensor_id;
    float temperature;
} SensorData;

int main() {
    int num_sensors = 5;
    SensorData sensors[MAX_SENSORS];
    int num_samples = 0;
    int sample_index = 0;
    int sensor_index = 0;
    float avg_temperature = 0.0;
    float max_temperature = 0.0;
    float min_temperature = 0.0;
    float temp_sum = 0.0;

    for (sensor_index = 0; sensor_index < num_sensors; sensor_index++) {
        sensors[sensor_index].sensor_id = sensor_index + 1;
        sensors[sensor_index].temperature = rand() % 101 + 20.0;
    }

    while (TRUE) {
        for (sensor_index = 0; sensor_index < num_sensors; sensor_index++) {
            sensors[sensor_index].temperature = rand() % 101 + 20.0;
            avg_temperature += sensors[sensor_index].temperature;
            if (sensors[sensor_index].temperature > max_temperature) {
                max_temperature = sensors[sensor_index].temperature;
            }
            if (sensors[sensor_index].temperature < min_temperature) {
                min_temperature = sensors[sensor_index].temperature;
            }
        }

        if (num_samples == MAX_SAMPLES) {
            avg_temperature /= num_sensors;
            printf("Average temperature: %.2f\n", avg_temperature);
            printf("Maximum temperature: %.2f\n", max_temperature);
            printf("Minimum temperature: %.2f\n", min_temperature);
            num_samples = 0;
        }

        num_samples++;
    }

    return 0;
}