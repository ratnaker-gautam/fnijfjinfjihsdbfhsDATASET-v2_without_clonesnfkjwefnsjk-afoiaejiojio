//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#define MAX_FLOOR 10
#define MAX_ELEVATORS 3

typedef struct Elevator {
    int current_floor;
    int target_floor;
    int direction;
    pthread_t thread_id;
    sem_t lock;
} Elevator;

Elevator elevators[MAX_ELEVATORS];
sem_t floors[MAX_FLOOR];

void elevator_init(Elevator *elevator) {
    elevator->current_floor = 0;
    elevator->target_floor = 0;
    elevator->direction = 1;
    sem_init(&elevator->lock, 0, 1);
}

void elevator_run(Elevator *elevator) {
    while (1) {
        sem_wait(&elevator->lock);
        // Check if there are any pending requests
        for (int i = 0; i < MAX_FLOOR; i++) {
            if (sem_trywait(&floors[i]) == 0) {
                // If there is a request, set the target floor and direction
                elevator->target_floor = i;
                if (i > elevator->current_floor) {
                    elevator->direction = 1;
                } else if (i < elevator->current_floor) {
                    elevator->direction = -1;
                }
                break;
            }
        }
        sem_post(&elevator->lock);
        // If there are no pending requests, wait for one
        if (elevator->target_floor == elevator->current_floor) {
            sem_wait(&elevator->lock);
            sem_post(&elevator->lock);
        }
        // Move the elevator
        elevator->current_floor += elevator->direction;
        // If the elevator has reached its target floor, reset the target floor and direction
        if (elevator->current_floor == elevator->target_floor) {
            elevator->target_floor = 0;
            elevator->direction = 0;
        }
    }
}

void passenger_request(int floor) {
    sem_wait(&floors[floor]);
}

int main() {
    // Initialize the elevators
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevator_init(&elevators[i]);
    }
    // Initialize the floors
    for (int i = 0; i < MAX_FLOOR; i++) {
        sem_init(&floors[i], 0, 0);
    }
    // Start the elevator threads
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        pthread_create(&elevators[i].thread_id, NULL, (void *(*)(void *))elevator_run, &elevators[i]);
    }
    // Simulate passenger requests
    while (1) {
        int floor = rand() % MAX_FLOOR;
        passenger_request(floor);
    }
    return 0;
}