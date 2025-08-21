//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TEMP_SENSORS 10
#define MAX_TEMP_SAMPLES 1000

struct temp_sensor {
    char name[20];
    int sample_count;
    float samples[MAX_TEMP_SAMPLES];
    float min_temp;
    float max_temp;
    float avg_temp;
};

void init_temp_sensor(struct temp_sensor *sensor, char *name) {
    strcpy(sensor->name, name);
    sensor->sample_count = 0;
    for (int i = 0; i < MAX_TEMP_SAMPLES; i++) {
        sensor->samples[i] = 0;
    }
    sensor->min_temp = 9999;
    sensor->max_temp = -9999;
    sensor->avg_temp = 0;
}

void add_temp_sample(struct temp_sensor *sensor, float temp) {
    if (sensor->sample_count >= MAX_TEMP_SAMPLES) {
        return;
    }
    sensor->samples[sensor->sample_count++] = temp;
    if (temp < sensor->min_temp) {
        sensor->min_temp = temp;
    }
    if (temp > sensor->max_temp) {
        sensor->max_temp = temp;
    }
    sensor->avg_temp += temp;
}

void print_temp_sensor(struct temp_sensor *sensor) {
    printf("Sensor: %s\n", sensor->name);
    printf("Min Temp: %.2f\n", sensor->min_temp);
    printf("Max Temp: %.2f\n", sensor->max_temp);
    printf("Avg Temp: %.2f\n", sensor->avg_temp);
}

int main() {
    struct temp_sensor sensors[MAX_TEMP_SENSORS];
    int num_sensors = 0;

    // Initialize temperature sensors
    init_temp_sensor(&sensors[num_sensors++], "CPU");
    init_temp_sensor(&sensors[num_sensors++], "GPU");
    init_temp_sensor(&sensors[num_sensors++], "HDD");

    // Simulate temperature readings
    for (int i = 0; i < 100; i++) {
        add_temp_sample(&sensors[0], 50 + rand() % 10);
        add_temp_sample(&sensors[1], 70 + rand() % 20);
        add_temp_sample(&sensors[2], 40 + rand() % 5);
    }

    // Print temperature readings
    for (int i = 0; i < num_sensors; i++) {
        print_temp_sensor(&sensors[i]);
    }

    return 0;
}