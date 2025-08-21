//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <limits.h>

#define TRUE 1
#define FALSE 0
#define MAX_SENSORS 4
#define MAX_SAMPLES 1000
#define SAMPLE_INTERVAL 1 // in seconds

// Sensor data structure
typedef struct {
    char name[20];
    float temperature;
    time_t last_updated;
} Sensor;

// Function prototypes
void init_sensors(Sensor sensors[]);
void update_temperature(Sensor *sensor);
void print_sensor_data(Sensor sensors[]);
int main() {
    Sensor sensors[MAX_SENSORS];
    init_sensors(sensors);

    while (TRUE) {
        for (int i = 0; i < MAX_SENSORS; i++) {
            update_temperature(&sensors[i]);
        }
        print_sensor_data(sensors);
        sleep(SAMPLE_INTERVAL);
    }

    return 0;
}

void init_sensors(Sensor sensors[]) {
    for (int i = 0; i < MAX_SENSORS; i++) {
        sensors[i].temperature = 0;
        sensors[i].last_updated = 0;
    }
}

void update_temperature(Sensor *sensor) {
    time_t now = time(NULL);
    if (difftime(now, sensor->last_updated) >= SAMPLE_INTERVAL) {
        sensor->temperature = rand() % 100; // Simulate temperature change
        sensor->last_updated = now;
    }
}

void print_sensor_data(Sensor sensors[]) {
    printf("Sensor Data:\n");
    printf("-----------------\n");
    for (int i = 0; i < MAX_SENSORS; i++) {
        if (sensors[i].temperature!= 0) {
            printf("Sensor %d: %.2f C\n", i+1, sensors[i].temperature);
        }
    }
    printf("-----------------\n");
}