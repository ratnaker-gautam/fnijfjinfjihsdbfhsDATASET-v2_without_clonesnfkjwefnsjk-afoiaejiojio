//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <time.h>

#define SENSOR_COUNT 10

typedef struct {
    int id;
    float temperature;
    pthread_t thread;
    bool running;
} Sensor;

Sensor sensors[SENSOR_COUNT];

void* sensor_thread(void* arg) {
    Sensor* sensor = (Sensor*)arg;

    while (sensor->running) {
        // Simulate temperature reading
        sensor->temperature = (float)(rand() % 100) / 10.0;

        // Print temperature reading
        printf("Sensor %d: %.1f°C\n", sensor->id, sensor->temperature);

        // Sleep for a random amount of time
        sleep(rand() % 3);
    }

    return NULL;
}

void start_sensors() {
    for (int i = 0; i < SENSOR_COUNT; i++) {
        sensors[i].id = i;
        sensors[i].temperature = 0.0;
        sensors[i].running = true;
        pthread_create(&sensors[i].thread, NULL, sensor_thread, &sensors[i]);
    }
}

void stop_sensors() {
    for (int i = 0; i < SENSOR_COUNT; i++) {
        sensors[i].running = false;
        pthread_join(sensors[i].thread, NULL);
    }
}

int main() {
    srand(time(NULL));

    start_sensors();

    // Run for 10 seconds
    sleep(10);

    stop_sensors();

    return 0;
}