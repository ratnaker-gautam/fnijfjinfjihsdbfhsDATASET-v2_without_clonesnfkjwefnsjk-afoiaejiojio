//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <semaphore.h>

#define NUM_CARS 10
#define NUM_LANES 3
#define ROAD_LENGTH 15
#define SIMULATION_TIME 30

typedef struct {
    int id;
    int position;
    int lane;
} Car;

Car cars[NUM_CARS];
sem_t lane_semaphores[NUM_LANES];

void* move_car(void* arg) {
    Car* car = (Car*) arg;

    while (car->position < ROAD_LENGTH) {
        // Move to next lane if in the last lane
        if (car->lane < NUM_LANES - 1) {
            sem_wait(&lane_semaphores[car->lane]);
            printf("Car %d in lane %d is moving from position %d\n", car->id, car->lane, car->position);
            sleep(1); // Simulate moving
            car->position++;
            printf("Car %d moved to position %d in lane %d\n", car->id, car->position, car->lane);
            sem_post(&lane_semaphores[car->lane]);
        } else {
            // If in the last lane, just move forward
            printf("Car %d is at the end of the lane, moving to position %d\n", car->id, car->position);
            sleep(1); // Simulate moving
            car->position++;
            printf("Car %d moved to position %d\n", car->id, car->position);
        }

        // Check if the car reached the destination
        if (car->position >= ROAD_LENGTH) {
            printf("Car %d has reached the destination!\n", car->id);
            break;
        }

        // Randomly switch lanes before moving again
        if (rand() % 2 == 0 && car->lane < NUM_LANES - 1) {
            car->lane++;
            printf("Car %d changed to lane %d\n", car->id, car->lane);
        }
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t car_threads[NUM_CARS];

    // Initialize lane semaphores
    for (int i = 0; i < NUM_LANES; i++) {
        sem_init(&lane_semaphores[i], 0, 1);
    }

    // Create and initialize cars
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0;
        cars[i].lane = 0; // Start in lane 0
        pthread_create(&car_threads[i], NULL, move_car, (void*) &cars[i]);
    }

    // Run the simulation for a set time
    sleep(SIMULATION_TIME);

    // Cleanup
    for (int i = 0; i < NUM_CARS; i++) {
        pthread_cancel(car_threads[i]); // Stop all threads
        pthread_join(car_threads[i], NULL);
    }

    // Destroy semaphores
    for (int i = 0; i < NUM_LANES; i++) {
        sem_destroy(&lane_semaphores[i]);
    }

    printf("Simulation finished. All cars processed.\n");
    return 0;
}