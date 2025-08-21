//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define MAX_SENSORS 5
#define THRESHOLD 75.0

typedef struct {
    int id;
    float temperature;
} TemperatureSensor;

TemperatureSensor sensors[MAX_SENSORS];
pthread_mutex_t lock;

void *read_sensor(void *arg) {
    TemperatureSensor *sensor = (TemperatureSensor *)arg;
    while (1) {
        // Simulate reading a temperature from the sensor
        float new_temp = (rand() % 100) + (rand() % 100) / 100.0; // Random temperature between 0 and 100
        pthread_mutex_lock(&lock);
        sensor->temperature = new_temp;
        printf("Sensor %d: New Temperature Reading: %.2f\n", sensor->id, sensor->temperature);
        pthread_mutex_unlock(&lock);
        
        // Sleep for a random amount of time (1-3 seconds)
        sleep(rand() % 3 + 1);
    }
    return NULL;
}

void *monitor_temperature(void *arg) {
    while (1) {
        for (int i = 0; i < MAX_SENSORS; i++) {
            pthread_mutex_lock(&lock);
            if (sensors[i].temperature > THRESHOLD) {
                printf("ALERT! Sensor %d has crossed the threshold with temperature: %.2f\n", sensors[i].id, sensors[i].temperature);
            } else {
                printf("Sensor %d is within safe limits: %.2f\n", sensors[i].id, sensors[i].temperature);
            }
            pthread_mutex_unlock(&lock);
        }
        // Sleep for 5 seconds before checking again
        sleep(5);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    
    pthread_t sensor_threads[MAX_SENSORS];
    pthread_t monitor_thread;

    // Initialize sensors and create threads for each
    pthread_mutex_init(&lock, NULL);
    
    for (int i = 0; i < MAX_SENSORS; i++) {
        sensors[i].id = i + 1;
        sensors[i].temperature = 0.0;
        pthread_create(&sensor_threads[i], NULL, read_sensor, (void *)&sensors[i]);
    }

    // Create the temperature monitor thread
    pthread_create(&monitor_thread, NULL, monitor_temperature, NULL);

    // Wait for all threads to finish (they won't, since they run indefinitely)
    for (int i = 0; i < MAX_SENSORS; i++) {
        pthread_join(sensor_threads[i], NULL); // This won't actually be used
    }
    
    pthread_join(monitor_thread, NULL); // This also won't actually be used
    
    // Cleanup
    pthread_mutex_destroy(&lock);
    
    return 0;
}