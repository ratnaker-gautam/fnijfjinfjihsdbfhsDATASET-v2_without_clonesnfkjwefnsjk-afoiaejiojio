//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <pthread.h>
#include <sys/time.h>

#define NUM_SENSORS 4
#define SENSOR_THRESHOLD 25
#define COOLDOWN_THRESHOLD 15
#define COOLDOWN_DURATION 5

int sensor_data[NUM_SENSORS];
int sensor_status[NUM_SENSORS];

void *monitor_sensors(void *arg) {
    int sensor_index = (int) arg;
    while (1) {
        if (sensor_status[sensor_index] == 1) {
            sensor_data[sensor_index] = rand() % 50 + 20;
            printf("Sensor %d reading: %d\n", sensor_index, sensor_data[sensor_index]);
            if (sensor_data[sensor_index] >= SENSOR_THRESHOLD) {
                printf("Sensor %d is overheating!\n", sensor_index);
                usleep(500000); // simulate a cooldown period
            }
        }
        usleep(1000000); // simulate a sensor reading interval
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_SENSORS];
    int i;

    for (i = 0; i < NUM_SENSORS; i++) {
        sensor_status[i] = 1;
        pthread_create(&threads[i], NULL, monitor_sensors, (void *) i);
    }

    while (1) {
        printf("Current sensor readings:\n");
        for (i = 0; i < NUM_SENSORS; i++) {
            if (sensor_status[i] == 1) {
                printf("Sensor %d: %d\n", i, sensor_data[i]);
            } else {
                printf("Sensor %d is offline.\n", i);
            }
        }
        usleep(5000000); // simulate a dashboard refresh interval
    }

    return 0;
}