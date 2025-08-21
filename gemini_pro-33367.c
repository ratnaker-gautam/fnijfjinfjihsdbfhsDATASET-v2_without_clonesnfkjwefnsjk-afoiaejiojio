//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: multi-threaded
#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

#define NUM_SENSORS 3

// Sensor data structure
typedef struct {
    int steps;
    int heart_rate;
    int calories_burned;
} sensor_data_t;

// Thread function for each sensor
void *sensor_thread(void *arg) {
    // Get the sensor index
    int index = *(int *)arg;

    // Generate random sensor data
    sensor_data_t data;
    data.steps = rand() % 1000;
    data.heart_rate = rand() % 150;
    data.calories_burned = rand() % 500;

    // Print the sensor data
    printf("Sensor %d: steps=%d, heart_rate=%d, calories_burned=%d\n", index, data.steps, data.heart_rate, data.calories_burned);

    return NULL;
}

int main() {
    // Create an array of thread IDs
    pthread_t sensor_threads[NUM_SENSORS];

    // Create an array of sensor indices
    int sensor_indices[NUM_SENSORS];
    for (int i = 0; i < NUM_SENSORS; i++) {
        sensor_indices[i] = i;
    }

    // Create the sensor threads
    for (int i = 0; i < NUM_SENSORS; i++) {
        pthread_create(&sensor_threads[i], NULL, sensor_thread, &sensor_indices[i]);
    }

    // Join the sensor threads
    for (int i = 0; i < NUM_SENSORS; i++) {
        pthread_join(sensor_threads[i], NULL);
    }

    return 0;
}