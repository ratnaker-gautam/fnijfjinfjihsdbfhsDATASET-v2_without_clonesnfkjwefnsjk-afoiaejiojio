//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define NUM_SENSORS 4
#define SAMPLE_RATE 1000 // milliseconds
#define MAX_SAMPLES 100

typedef struct {
    char name[20];
    double temperature;
    time_t timestamp;
} SensorData;

void read_sensors(SensorData sensors[NUM_SENSORS]) {
    // TODO: Implement sensor reading code here
}

void log_data(SensorData sensor_data) {
    FILE *log_file = fopen("temperature_log.txt", "a");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    fprintf(log_file, "%s,%.2f,%ld\n", sensor_data.name, sensor_data.temperature, sensor_data.timestamp);

    fclose(log_file);
}

int main() {
    SensorData sensors[NUM_SENSORS];
    memset(sensors, 0, sizeof(sensors));

    for (int i = 0; i < NUM_SENSORS; i++) {
        sprintf(sensors[i].name, "Sensor %d", i + 1);
    }

    while (1) {
        read_sensors(sensors);

        for (int i = 0; i < NUM_SENSORS; i++) {
            log_data(sensors[i]);
            printf("Sensor %s: %.2f°C\n", sensors[i].name, sensors[i].temperature);
        }

        sleep(SAMPLE_RATE / 1000);
    }

    return 0;
}