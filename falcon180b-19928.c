//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_SENSORS 4
#define SENSOR_DATA_SIZE 1000

typedef struct {
    int sensor_id;
    double data[SENSOR_DATA_SIZE];
    time_t timestamp;
} sensor_data_t;

sensor_data_t sensor_data[NUM_SENSORS];

void init_sensor(int sensor_id) {
    sensor_data[sensor_id].sensor_id = sensor_id;
    for (int i = 0; i < SENSOR_DATA_SIZE; i++) {
        sensor_data[sensor_id].data[i] = 0;
    }
}

void record_sensor_data(int sensor_id) {
    time_t now = time(NULL);
    sensor_data[sensor_id].timestamp = now;
    printf("Recording sensor data for sensor %d at %s\n", sensor_id, ctime(&now));
}

void print_sensor_data(int sensor_id) {
    printf("Sensor %d data:\n", sensor_id);
    for (int i = 0; i < SENSOR_DATA_SIZE; i++) {
        printf("%lf ", sensor_data[sensor_id].data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < NUM_SENSORS; i++) {
        init_sensor(i);
    }

    while (1) {
        int sensor_id = rand() % NUM_SENSORS;
        record_sensor_data(sensor_id);
        for (int i = 0; i < SENSOR_DATA_SIZE; i++) {
            sensor_data[sensor_id].data[i] = rand() % 1000;
        }
        print_sensor_data(sensor_id);
    }

    return 0;
}