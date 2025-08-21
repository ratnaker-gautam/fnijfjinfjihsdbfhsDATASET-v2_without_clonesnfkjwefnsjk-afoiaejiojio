//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define ROAD_LENGTH 10
#define NUM_CARS 5

typedef struct {
    int position;
    int id;
} Car;

Car cars[NUM_CARS];
pthread_mutex_t lock;

void* move_car(void* arg) {
    Car* car = (Car*) arg;
    while (car->position < ROAD_LENGTH) {
        sleep(1);
        
        pthread_mutex_lock(&lock);
        if (car->position < ROAD_LENGTH) {
            printf("Car %d is at position %d\n", car->id, car->position);
            car->position++;
        }
        pthread_mutex_unlock(&lock);
    }
    printf("Car %d has exited the road.\n", car->id);
    return NULL;
}

void traffic_light() {
    int state = 0; // 0 for Green, 1 for Red
    while (1) {
        sleep(3); // Change every 3 seconds
        state = !state;
        if (state == 0) {
            printf("Traffic Light: GREEN\n");
        } else {
            printf("Traffic Light: RED\n");
        }
    }
}

int main() {
    pthread_t threads[NUM_CARS];
    pthread_mutex_init(&lock, NULL);

    // Initialize cars
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].position = 0;
        cars[i].id = i + 1;
    }

    // Start traffic light in a separate thread
    pthread_t light_thread;
    pthread_create(&light_thread, NULL, (void*)traffic_light, NULL);

    // Start moving cars
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_create(&threads[i], NULL, move_car, (void*)&cars[i]);
    }

    // Wait for all cars to finish
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Cleanup
    pthread_mutex_destroy(&lock);
    printf("All cars have exited the road.\n");

    return 0;
}