//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_READINGS 100
#define TEMP_UPPER_THRESHOLD 75.0
#define TEMP_LOWER_THRESHOLD 60.0
#define TEMP_MONITORING_INTERVAL 5 // in seconds

typedef struct {
    float readings[MAX_READINGS];
    int count;
    pthread_mutex_t lock;
} TemperatureData;

void* temperature_sensor(void* arg) {
    TemperatureData* data = (TemperatureData*)arg;
    
    while (data->count < MAX_READINGS) {
        float temp = (rand() % 150); // Simulating temperature readings between 0 and 150
        pthread_mutex_lock(&data->lock);
        
        data->readings[data->count] = temp;
        data->count++;
        
        printf("Temperature sensor reading: %.2f°C\n", temp);
        if (temp > TEMP_UPPER_THRESHOLD) {
            printf("Warning: High temperature detected! (%.2f°C)\n", temp);
        } else if (temp < TEMP_LOWER_THRESHOLD) {
            printf("Warning: Low temperature detected! (%.2f°C)\n", temp);
        }
        
        pthread_mutex_unlock(&data->lock);
        sleep(TEMP_MONITORING_INTERVAL);
    }
    
    return NULL;
}

void display_temperature_data(TemperatureData* data) {
    printf("\nTemperature Readings Summary:\n");
    for (int i = 0; i < data->count; i++) {
        printf("Reading %d: %.2f°C\n", i + 1, data->readings[i]);
    }
}

int main() {
    TemperatureData data;
    data.count = 0;
    pthread_mutex_init(&data.lock, NULL);
    
    pthread_t sensor_thread;
    if (pthread_create(&sensor_thread, NULL, temperature_sensor, (void*)&data) != 0) {
        perror("Failed to create sensor thread");
        return 1;
    }
    
    while (data.count < MAX_READINGS) {
        sleep(30); // Let the temperature sensor run for a while
    }
    
    pthread_join(sensor_thread, NULL);
    
    pthread_mutex_lock(&data.lock);
    display_temperature_data(&data);
    pthread_mutex_unlock(&data.lock);

    pthread_mutex_destroy(&data.lock);
    return 0;
}