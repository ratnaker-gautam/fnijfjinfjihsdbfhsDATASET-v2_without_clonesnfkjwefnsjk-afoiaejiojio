//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include <stdbool.h>
#include <time.h>

#define MAX_TEMP 100
#define MIN_TEMP -20
#define TEMP_CHANGE_INTERVAL 5
#define MONITOR_INTERVAL 2

volatile bool keep_monitoring = true;

typedef struct {
    float current_temp;
    pthread_mutex_t lock;
} Temperature;

void* temperature_sensor(void* arg) {
    Temperature* temp = (Temperature*)arg;

    while (keep_monitoring) {
        pthread_mutex_lock(&temp->lock);
        temp->current_temp = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP + ((float)(rand() % 100)) / 100;
        pthread_mutex_unlock(&temp->lock);
        sleep(TEMP_CHANGE_INTERVAL);
    }

    return NULL;
}

void* temperature_monitor(void* arg) {
    Temperature* temp = (Temperature*)arg;

    while (keep_monitoring) {
        pthread_mutex_lock(&temp->lock);
        printf("Current Temperature: %.2f°C\n", temp->current_temp);
        pthread_mutex_unlock(&temp->lock);
        sleep(MONITOR_INTERVAL);
    }

    return NULL;
}

void signal_handler(int signal) {
    if (signal == SIGINT) {
        keep_monitoring = false;
        printf("\nStopping temperature monitor...\n");
    }
}

int main() {
    srand(time(NULL));
    signal(SIGINT, signal_handler);

    Temperature temp;
    temp.current_temp = 0.0;
    pthread_mutex_init(&temp.lock, NULL);

    pthread_t sensor_thread, monitor_thread;

    // Create the sensor and monitor threads
    pthread_create(&sensor_thread, NULL, temperature_sensor, (void*)&temp);
    pthread_create(&monitor_thread, NULL, temperature_monitor, (void*)&temp);

    // Wait for threads to finish
    pthread_join(sensor_thread, NULL);
    pthread_join(monitor_thread, NULL);

    pthread_mutex_destroy(&temp.lock);
    printf("Temperature monitor has stopped safely.\n");

    return 0;
}