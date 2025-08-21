//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define THRESHOLD_HIGH 75
#define THRESHOLD_LOW 65
#define MAX_READINGS 10

// Structure to hold temperature data
typedef struct {
    float temperature;
    int count;
} TemperatureData;

// Function to simulate temperature sensor
void* temperature_sensor(void* arg) {
    TemperatureData* data = (TemperatureData*)arg;
    srand(time(0));
    
    while (data->count < MAX_READINGS) {
        float reading = rand() % 101;  // Simulate temperature reading between 0-100
        data->temperature = reading;
        printf("Sensor: New temperature reading: %.2f °F\n", reading);
        data->count++;

        sleep(1);  // Wait for 1 second before next reading
    }
    
    return NULL;
}

// Function to monitor temperature and trigger alerts
void* temperature_monitor(void* arg) {
    TemperatureData* data = (TemperatureData*)arg;

    while (data->count < MAX_READINGS) {
        sleep(2);  // Check every 2 seconds

        if (data->temperature > THRESHOLD_HIGH) {
            printf("Monitor: High temperature alert! Current temp: %.2f °F\n", data->temperature);
        } else if (data->temperature < THRESHOLD_LOW) {
            printf("Monitor: Low temperature alert! Current temp: %.2f °F\n", data->temperature);
        } else {
            printf("Monitor: Temperature is normal: %.2f °F\n", data->temperature);
        }
    }
    
    return NULL;
}

int main() {
    pthread_t sensor_thread, monitor_thread;
    TemperatureData temp_data = {0.0, 0};

    // Create threads
    if (pthread_create(&sensor_thread, NULL, temperature_sensor, (void*)&temp_data) != 0) {
        perror("Failed to create sensor thread");
        return 1;
    }
    if (pthread_create(&monitor_thread, NULL, temperature_monitor, (void*)&temp_data) != 0) {
        perror("Failed to create monitor thread");
        return 1;
    }

    // Wait for threads to complete
    pthread_join(sensor_thread, NULL);
    pthread_join(monitor_thread, NULL);

    printf("Monitoring complete. Total readings taken: %d\n", temp_data.count);
    return 0;
}