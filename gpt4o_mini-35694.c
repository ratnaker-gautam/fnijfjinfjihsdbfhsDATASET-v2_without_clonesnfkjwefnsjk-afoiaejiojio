//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define ROAD_LENGTH 20
#define NUM_CARS 5
#define NUM_LOOPS 10
#define CAR_LENGTH 1 // Assume each car occupies 1 unit of road

typedef struct {
    int id;
    int position;
} Car;

Car cars[NUM_CARS];
int road[ROAD_LENGTH];

pthread_mutex_t road_mutex;

void *move_car(void *arg) {
    Car *car = (Car *) arg;
    int loops = 0;

    while (loops < NUM_LOOPS) {
        pthread_mutex_lock(&road_mutex);

        // Check for available space to move
        if (car->position + CAR_LENGTH < ROAD_LENGTH && road[car->position + CAR_LENGTH] == 0) {
            road[car->position] = 0; // Clear current position
            car->position++;         // Move car forward
            road[car->position] = car->id; // Occupy new position

            printf("Car %d moved to position %d\n", car->id, car->position);
            fflush(stdout);

            loops++;
        } else {
            printf("Car %d could not move from position %d\n", car->id, car->position);
            fflush(stdout);
        }

        pthread_mutex_unlock(&road_mutex);
        sleep(rand() % 2 + 1); // Random sleep between 1 to 2 seconds
    }

    return NULL;
}

void display_road() {
    pthread_mutex_lock(&road_mutex);
    printf("\nRoad: ");
    for (int i = 0; i < ROAD_LENGTH; i++) {
        if (road[i] == 0) {
            printf(". ");
        } else {
            printf("%d ", road[i]);
        }
    }
    printf("\n\n");
    pthread_mutex_unlock(&road_mutex);
}

int main() {
    srand(time(NULL));
    pthread_t car_threads[NUM_CARS];
    pthread_mutex_init(&road_mutex, NULL);

    // Initialize road
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = 0; // 0 indicates free space
    }

    // Initialize cars
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0; // Start at the beginning
        road[cars[i].position] = cars[i].id; // Occupy start position

        pthread_create(&car_threads[i], NULL, move_car, (void *) &cars[i]);
    }

    // Main loop to display the road
    for (int i = 0; i < NUM_LOOPS; i++) {
        display_road();
        sleep(1); // Screen refresh delay
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_join(car_threads[i], NULL);
    }

    pthread_mutex_destroy(&road_mutex);
    printf("Traffic simulation completed.\n");
    return 0;
}