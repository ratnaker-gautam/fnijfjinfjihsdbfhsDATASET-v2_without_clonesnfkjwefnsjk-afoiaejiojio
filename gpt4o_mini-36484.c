//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_READINGS 10
#define MAX_TEMPERATURE 100
#define MIN_TEMPERATURE 0

typedef struct {
    float readings[MAX_READINGS];
    int index;
    pthread_mutex_t lock;
} TemperatureData;

void *generateTemperature(void *arg) {
    TemperatureData *data = (TemperatureData *)arg;
    while(1) {
        float temp = (rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1)) + MIN_TEMPERATURE;

        pthread_mutex_lock(&data->lock);
        data->readings[data->index] = temp;
        printf("Generated temperature: %.2f\n", temp);
        data->index = (data->index + 1) % MAX_READINGS;
        pthread_mutex_unlock(&data->lock);

        usleep(500000); // Sleep for 500 milliseconds
    }
}

void *monitorTemperature(void *arg) {
    TemperatureData *data = (TemperatureData *)arg;
    while(1) {
        pthread_mutex_lock(&data->lock);
        
        float average = 0.0;
        for (int i = 0; i < MAX_READINGS; i++) {
            average += data->readings[i];
        }
        average /= MAX_READINGS;
        
        printf("Average temperature: %.2f\n", average);

        if (average > 75) {
            printf("Warning! High temperature detected: %.2f\n", average);
        }

        pthread_mutex_unlock(&data->lock);
        sleep(1); // Check temperature every second
    }
}

int main() {
    pthread_t generatorThread, monitorThread;
    TemperatureData data;

    // Initialize temperature data
    data.index = 0;
    for (int i = 0; i < MAX_READINGS; i++) {
        data.readings[i] = 0.0;
    }
    pthread_mutex_init(&data.lock, NULL);

    // Create threads for generating and monitoring temperatures
    pthread_create(&generatorThread, NULL, generateTemperature, (void *)&data);
    pthread_create(&monitorThread, NULL, monitorTemperature, (void *)&data);

    // Join threads (never actually reached in this infinite loop example)
    pthread_join(generatorThread, NULL);
    pthread_join(monitorThread, NULL);

    // Destroy mutex (never reached, but good practice)
    pthread_mutex_destroy(&data.lock);
    return 0;
}