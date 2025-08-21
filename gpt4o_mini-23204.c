//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_TEMP 100
#define MIN_TEMP -20
#define NUM_READINGS 10

typedef struct {
    int player_id;
    int temperature;
} SensorData;

void* monitor_temperature(void* arg) {
    SensorData* data = (SensorData*)arg;
    int reading_count = 0;

    while (reading_count < NUM_READINGS) {
        // Simulating temperature change
        data->temperature = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
        printf("Player %d: Current Temperature = %d°C\n", data->player_id, data->temperature);
        
        reading_count++;
        sleep(1); // Sleep for a second before the next reading
    }

    return NULL;
}

void* analyze_temperature(void* arg) {
    SensorData* data = (SensorData*)arg;

    while (1) {
        if (data->temperature > 75) {
            printf("Player %d: Warning! High Temperature = %d°C. Take action!\n", data->player_id, data->temperature);
        }
        else if (data->temperature < 0) {
            printf("Player %d: Warning! Low Temperature = %d°C. Take action!\n", data->player_id, data->temperature);
        } else {
            printf("Player %d: Temperature is normal = %d°C.\n", data->player_id, data->temperature);
        }
        sleep(2); // Analyze every two seconds
    }

    return NULL;
}

int main() {
    srand(time(NULL)); // Seed random number generator

    pthread_t monitor_thread1, analyze_thread1;
    pthread_t monitor_thread2, analyze_thread2;

    SensorData sensor1 = {1, 0};
    SensorData sensor2 = {2, 0};

    pthread_create(&monitor_thread1, NULL, monitor_temperature, (void*)&sensor1);
    pthread_create(&analyze_thread1, NULL, analyze_temperature, (void*)&sensor1);

    pthread_create(&monitor_thread2, NULL, monitor_temperature, (void*)&sensor2);
    pthread_create(&analyze_thread2, NULL, analyze_temperature, (void*)&sensor2);

    pthread_join(monitor_thread1, NULL);
    pthread_join(analyze_thread1, NULL);
    pthread_join(monitor_thread2, NULL);
    pthread_join(analyze_thread2, NULL);

    return 0;
}