//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define MAX_TEMPERATURE 100
#define MIN_TEMPERATURE -20
#define MONITOR_INTERVAL 5

typedef struct {
    int current_temperature;
    pthread_mutex_t lock;
} TemperatureMonitor;

void* temperature_sensor(void* arg) {
    TemperatureMonitor* monitor = (TemperatureMonitor*) arg;
    
    while (1) {
        // Simulate temperature reading
        int temperature_reading = rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1) + MIN_TEMPERATURE;
        
        pthread_mutex_lock(&monitor->lock);
        monitor->current_temperature = temperature_reading;
        printf("Sensor: Current temperature is %d°C\n", monitor->current_temperature);
        pthread_mutex_unlock(&monitor->lock);
        
        sleep(MONITOR_INTERVAL);
    }

    return NULL;
}

void* temperature_display(void* arg) {
    TemperatureMonitor* monitor = (TemperatureMonitor*) arg;
    
    while (1) {
        pthread_mutex_lock(&monitor->lock);
        printf("Display: Current monitored temperature is %d°C\n", monitor->current_temperature);
        pthread_mutex_unlock(&monitor->lock);
        
        sleep(MONITOR_INTERVAL);
    }

    return NULL;
}

int main() {
    srand(time(NULL));
    
    TemperatureMonitor monitor;
    monitor.current_temperature = 0;
    pthread_mutex_init(&monitor.lock, NULL);
    
    pthread_t sensor_thread, display_thread;

    // Create the temperature sensor thread
    if (pthread_create(&sensor_thread, NULL, temperature_sensor, &monitor) != 0) {
        perror("Failed to create sensor thread");
        return EXIT_FAILURE;
    }

    // Create the temperature display thread
    if (pthread_create(&display_thread, NULL, temperature_display, &monitor) != 0) {
        perror("Failed to create display thread");
        return EXIT_FAILURE;
    }

    // Wait for threads to complete (in this example, they run indefinitely)
    pthread_join(sensor_thread, NULL);
    pthread_join(display_thread, NULL);

    // Clean up
    pthread_mutex_destroy(&monitor.lock);
    return EXIT_SUCCESS;
}