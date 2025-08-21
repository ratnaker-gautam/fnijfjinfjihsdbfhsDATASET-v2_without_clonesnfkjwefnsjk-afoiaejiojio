//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_SENSORS 5
#define MAX_TEMP 40
#define MIN_TEMP 20

typedef struct {
    int sensor_id;
    float temperature;
} SensorData;

SensorData sensors[NUM_SENSORS];

void *read_temperature(void *arg) {
    int sensor_id = *((int*)arg);
    while (1) {
        // Simulating temperature reading
        sensors[sensor_id].temperature = MIN_TEMP + (rand() % (MAX_TEMP - MIN_TEMP + 1));
        printf("Sensor %d: Current Temperature: %.2f°C\n", sensor_id, sensors[sensor_id].temperature);
        sleep(2); // wait for 2 seconds before next reading
    }
    return NULL;
}

void *monitor_temperatures(void *arg) {
    while (1) {
        sleep(5); // aggregate readings every 5 seconds
        float average_temp = 0.0;
        
        for (int i = 0; i < NUM_SENSORS; i++) {
            average_temp += sensors[i].temperature;
        }
        
        average_temp /= NUM_SENSORS;
        printf("\n--- Average Temperature from all sensors: %.2f°C ---\n", average_temp);
    }
    return NULL;
}

int main() {
    pthread_t sensor_threads[NUM_SENSORS];
    pthread_t monitor_thread;
    int sensor_ids[NUM_SENSORS];
    
    srand(time(NULL)); // Seed random number generator

    // Initialize sensor threads
    for (int i = 0; i < NUM_SENSORS; i++) {
        sensor_ids[i] = i;
        sensors[i].sensor_id = i;
        if (pthread_create(&sensor_threads[i], NULL, read_temperature, (void*)&sensor_ids[i]) != 0) {
            fprintf(stderr, "Error creating sensor thread %d\n", i);
            return 1;
        }
    }

    // Create monitoring thread
    if (pthread_create(&monitor_thread, NULL, monitor_temperatures, NULL) != 0) {
        fprintf(stderr, "Error creating monitor thread\n");
        return 1;
    }

    // Wait for sensor threads to finish (this will not happen in this design)
    for (int i = 0; i < NUM_SENSORS; i++) {
        pthread_join(sensor_threads[i], NULL);
    }
    
    // Wait for the monitoring thread to finish (this will not happen in this design)
    pthread_join(monitor_thread, NULL);
    
    return 0;
}