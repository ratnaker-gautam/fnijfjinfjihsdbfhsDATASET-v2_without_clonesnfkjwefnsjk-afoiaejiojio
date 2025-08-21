//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define MAX_SENSORS 5
#define MAX_TEMPERATURE 100
#define MIN_TEMPERATURE 0

typedef struct {
    int id;
    float currentTemperature;
    pthread_mutex_t lock;
} TemperatureSensor;

TemperatureSensor sensors[MAX_SENSORS];

void *monitor_temperature(void *arg) {
    TemperatureSensor *sensor = (TemperatureSensor *)arg;
    
    while (1) {
        // Simulate reading a temperature value
        float newTemperature = rand() % (MAX_TEMPERATURE + 1);
        
        // Lock sensor to update temperature value
        pthread_mutex_lock(&sensor->lock);
        sensor->currentTemperature = newTemperature;
        printf("Sensor %d: Current Temperature: %.2f°C\n", sensor->id, sensor->currentTemperature);
        pthread_mutex_unlock(&sensor->lock);
        
        // Sleep for a second before the next reading
        sleep(1);
    }
    return NULL;
}

void display_temperature() {
    while (1) {
        printf("\nCurrent Temperatures across all sensors:\n");
        for (int i = 0; i < MAX_SENSORS; i++) {
            pthread_mutex_lock(&sensors[i].lock);
            printf("Sensor %d: %.2f°C\n", sensors[i].id, sensors[i].currentTemperature);
            pthread_mutex_unlock(&sensors[i].lock);
        }
        printf("\n");
        sleep(5); // Update display every 5 seconds
    }
}

int main() {
    pthread_t sensorThreads[MAX_SENSORS];
    
    // Initialize sensors
    for (int i = 0; i < MAX_SENSORS; i++) {
        sensors[i].id = i + 1;
        sensors[i].currentTemperature = 0.0;
        pthread_mutex_init(&sensors[i].lock, NULL);
    }
    
    // Create sensor monitoring threads
    for (int i = 0; i < MAX_SENSORS; i++) {
        if (pthread_create(&sensorThreads[i], NULL, monitor_temperature, (void *)&sensors[i]) != 0) {
            fprintf(stderr, "Error creating sensor thread %d\n", i + 1);
            exit(EXIT_FAILURE);
        }
    }
    
    // Start displaying temperatures
    display_temperature();
    
    // Join threads (though this will never happen in the current code)
    for (int i = 0; i < MAX_SENSORS; i++) {
        pthread_join(sensorThreads[i], NULL);
    }
    
    // Cleanup mutexes
    for (int i = 0; i < MAX_SENSORS; i++) {
        pthread_mutex_destroy(&sensors[i].lock);
    }

    return 0;
}