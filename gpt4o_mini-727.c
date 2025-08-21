//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define NUM_CARS 10
#define NUM_LANES 3
#define ROAD_LENGTH 50
#define SIM_TIME 300 // in seconds

typedef struct {
    int id;
    int lane;
    int position;
    int speed;
} Car;

Car cars[NUM_CARS];
pthread_mutex_t lane_locks[NUM_LANES];

void* moveCar(void* arg) {
    Car *car = (Car*)arg;

    while (car->position < ROAD_LENGTH) {
        pthread_mutex_lock(&lane_locks[car->lane]);

        car->position += car->speed;
        if (car->position > ROAD_LENGTH) {
            car->position = ROAD_LENGTH; // keep within road limits
        }

        pthread_mutex_unlock(&lane_locks[car->lane]);

        printf("Car %d is at position %d in lane %d\n", car->id, car->position, car->lane);
        sleep(1);
    }

    printf("Car %d has reached the end of the road.\n", car->id);
    return NULL;
}

void initializeCars() {
    srand(time(NULL));

    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].lane = rand() % NUM_LANES; // Random lane assignment
        cars[i].position = 0;
        cars[i].speed = rand() % 3 + 1; // Speed between 1 and 3
    }
}

void initializeLaneLocks() {
    for (int i = 0; i < NUM_LANES; i++) {
        pthread_mutex_init(&lane_locks[i], NULL);
    }
}

void cleanupLaneLocks() {
    for (int i = 0; i < NUM_LANES; i++) {
        pthread_mutex_destroy(&lane_locks[i]);
    }
}

int main() {
    pthread_t car_threads[NUM_CARS];
    
    initializeLaneLocks();
    initializeCars();

    for (int i = 0; i < NUM_CARS; i++) {
        pthread_create(&car_threads[i], NULL, moveCar, (void*)&cars[i]);
    }

    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(car_threads[i], NULL);
    }

    cleanupLaneLocks();
    
    printf("Traffic simulation completed successfully.\n");
    return 0;
}