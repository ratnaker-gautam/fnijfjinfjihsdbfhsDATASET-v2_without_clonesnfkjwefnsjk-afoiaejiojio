//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_CARS 5
#define ROAD_LENGTH 10

typedef struct {
    int id;
    int position;
    pthread_mutex_t *road_mutex;
} Car;

void *drive(void *arg) {
    Car *car = (Car *)arg;

    while (car->position < ROAD_LENGTH) {
        pthread_mutex_lock(car->road_mutex);
        
        if (car->position < ROAD_LENGTH - 1) {
            printf("Car %d is at position %d\n", car->id, car->position);
            car->position += 1;
        } else {
            printf("Car %d has reached the end of the road.\n", car->id);
        }

        pthread_mutex_unlock(car->road_mutex);
        sleep(rand() % 2 + 1); // Random sleep to simulate driving time
    }

    return NULL;
}

void *traffic_monitor(void *arg) {
    Car *cars = (Car *)arg;

    while (1) {
        sleep(1);
        printf("Traffic Monitor Status:\n");
        for (int i = 0; i < NUM_CARS; i++) {
            printf("Car %d is at position %d\n", cars[i].id, cars[i].position);
        }
        printf("\n");
    }

    return NULL;
}

int main() {
    pthread_t car_threads[NUM_CARS];
    pthread_t monitor_thread;
    pthread_mutex_t road_mutex;
    Car cars[NUM_CARS];

    // Initialize the mutex
    pthread_mutex_init(&road_mutex, NULL);

    srand(time(NULL));

    // Create Car objects and threads
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0;
        cars[i].road_mutex = &road_mutex;
        pthread_create(&car_threads[i], NULL, drive, (void *)&cars[i]);
    }

    // Create Traffic Monitor thread
    pthread_create(&monitor_thread, NULL, traffic_monitor, (void *)cars);

    // Wait for car threads to finish
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(car_threads[i], NULL);
    }

    // Optionally, the monitor can be killed if needed
    pthread_cancel(monitor_thread);
    pthread_join(monitor_thread, NULL);

    // Destroy mutex
    pthread_mutex_destroy(&road_mutex);
    
    printf("All cars have finished driving.\n");

    return 0;
}