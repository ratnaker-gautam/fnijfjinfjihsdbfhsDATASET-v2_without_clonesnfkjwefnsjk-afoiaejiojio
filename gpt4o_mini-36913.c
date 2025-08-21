//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_FLOORS 10
#define MAX_CAPACITY 5

typedef struct Elevator {
    int current_floor;
    int direction; // -1 for down, 1 for up
    int passengers[MAX_CAPACITY];
    int passenger_count;
    sem_t mutex;
    sem_t full;
    sem_t empty;
} Elevator;

Elevator elevator;

void* elevator_function(void* arg) {
    while (1) {
        sem_wait(&elevator.empty); // Wait if the elevator is empty
        sem_wait(&elevator.mutex); // Lock access to elevator

        if (elevator.passenger_count > 0) {
            printf("Elevator at floor %d with %d passengers\n", elevator.current_floor, elevator.passenger_count);
            sleep(1); // Time taken to reach the floor
            elevator.current_floor += elevator.direction;

            if (elevator.current_floor >= MAX_FLOORS || elevator.current_floor < 0) {
                elevator.direction *= -1; // Change direction if at boundary
                elevator.current_floor += elevator.direction; // Correct position
            }

            printf("Elevator going to floor %d\n", elevator.current_floor);
        } else {
            printf("Elevator is idle at floor %d\n", elevator.current_floor);
        }
        
        sem_post(&elevator.mutex); // Release lock

        if (elevator.passenger_count == 0) {
            sleep(2); // Wait if empty
        }
        
        sem_post(&elevator.full); // Signal the elevator is full
    }
    return NULL;
}

void* passenger_function(void* arg) {
    int requested_floor = rand() % MAX_FLOORS;
    printf("Passenger requesting floor %d\n", requested_floor);
    
    sem_wait(&elevator.full); // Wait until there is space

    sem_wait(&elevator.mutex); // Lock access to elevator
    elevator.passengers[elevator.passenger_count] = requested_floor;
    elevator.passenger_count++;
    printf("Passenger entered elevator; now %d passengers\n", elevator.passenger_count);

    if (elevator.current_floor < requested_floor) {
        elevator.direction = 1; // go up
    } else if (elevator.current_floor > requested_floor) {
        elevator.direction = -1; // go down
    }

    sem_post(&elevator.mutex); // Release lock

    // Simulate travel time
    while (elevator.current_floor != requested_floor) {
        sleep(1);
    }

    sem_wait(&elevator.mutex); // Lock access to elevator
    elevator.passenger_count--;
    printf("Passenger has exited elevator; now %d passengers\n", elevator.passenger_count);
    sem_post(&elevator.mutex); // Release lock

    return NULL;
}

int main() {
    pthread_t elevator_thread;
    int passenger_count = 10; // Number of passengers to simulate

    // Initialize Elevator
    elevator.current_floor = 0;
    elevator.direction = 1; // Start going up
    elevator.passenger_count = 0;
    sem_init(&elevator.mutex, 0, 1);
    sem_init(&elevator.full, 0, MAX_CAPACITY);
    sem_init(&elevator.empty, 0, 0);

    pthread_create(&elevator_thread, NULL, elevator_function, NULL);

    // Creating passenger threads
    pthread_t passengers[passenger_count];
    for (int i = 0; i < passenger_count; i++) {
        pthread_create(&passengers[i], NULL, passenger_function, NULL);
        sleep(rand() % 2); // Random arrival times of passengers
    }

    // Joining passenger threads
    for (int i = 0; i < passenger_count; i++) {
        pthread_join(passengers[i], NULL);
    }

    // Clean up and wait for elevator
    sleep(5);
    return 0;
}