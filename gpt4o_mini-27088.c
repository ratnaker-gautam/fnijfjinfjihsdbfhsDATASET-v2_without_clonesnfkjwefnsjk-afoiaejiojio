//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_FLOORS 10
#define MAX_CAPACITY 5

// Elevator state representation
typedef struct {
    int current_floor;
    int direction; // 1 for up, -1 for down, 0 for idle
    int capacity;
    int passengers;
} Elevator;

// Passenger representation
typedef struct {
    int id;
    int start_floor;
    int destination_floor;
} Passenger;

// Semaphore for managing passengers in the elevator
sem_t elevator_sem;
Elevator elevator;

// Function to move the elevator
void *operate_elevator(void *arg) {
    while (1) {
        for (int floor = 0; floor < MAX_FLOORS; floor++) {
            if (elevator.direction == 0) {
                elevator.current_floor = floor;
                printf("Elevator is at floor %d\n", elevator.current_floor);
                sleep(1);
            }
            // Check if any passengers need to get on/off
            if (elevator.current_floor == floor) {
                printf("Elevator at floor %d: ", elevator.current_floor);
                if (elevator.passengers > 0) {
                    printf("Passengers getting off.\n");
                    elevator.passengers = 0; // Simulate all passengers getting off
                } else if (elevator.capacity < MAX_CAPACITY) {
                    printf("Passengers getting on (Capacity before: %d)\n", elevator.capacity);
                    elevator.passengers++;
                    elevator.capacity++;
                    printf("Passengers getting on (Capacity now: %d)\n", elevator.capacity);
                }
            }
            // If elevator is full, go up
            if (elevator.capacity >= MAX_CAPACITY) {
                elevator.direction = 1;
                printf("Elevator is full, moving up...\n");
            }
            // If no passengers, go down
            if (elevator.passengers == 0 && elevator.direction != 0) {
                elevator.direction = -1;
                printf("No passengers, moving down...\n");
            }
        }
        
        if (elevator.direction == 1) {
            elevator.direction = 0; // Stop moving up for a moment
        } else if (elevator.direction == -1) {
            elevator.direction = 0; // Stop moving down for a moment
        }
    }
    return NULL;
}

// Function to simulate passenger requests
void *passenger_request(void *arg) {
    int passenger_id = *((int *)arg);
    Passenger passenger;
    passenger.id = passenger_id;
    passenger.start_floor = rand() % MAX_FLOORS;
    passenger.destination_floor = rand() % MAX_FLOORS;

    // Ensure start and destination floors are different
    while (passenger.start_floor == passenger.destination_floor) {
        passenger.destination_floor = rand() % MAX_FLOORS;
    }

    printf("Passenger %d requests elevator from floor %d to floor %d.\n",
           passenger.id, passenger.start_floor, passenger.destination_floor);

    // Simulate waiting for the elevator
    sleep(rand() % 3 + 1);
    sem_wait(&elevator_sem);

    // Update elevator state
    elevator.capacity++;
    elevator.passengers++;
    printf("Passenger %d is now in the elevator.\n", passenger.id);

    sem_post(&elevator_sem);
    sleep(rand() % 3 + 1); // Simulate time to reach destination

    sem_wait(&elevator_sem);
    elevator.passengers--;
    elevator.capacity--;
    printf("Passenger %d has exited the elevator at floor %d.\n",
           passenger.id, passenger.destination_floor);
    sem_post(&elevator_sem);

    return NULL;
}

int main() {
    pthread_t elevator_thread;
    pthread_t passenger_threads[10];
    int passenger_ids[10];
    
    // Initialize elevator
    elevator.current_floor = 0;
    elevator.direction = 0;
    elevator.capacity = 0;
    elevator.passengers = 0;

    // Initialize semaphore
    sem_init(&elevator_sem, 0, 1);
    
    // Create elevator operating thread
    pthread_create(&elevator_thread, NULL, operate_elevator, NULL);

    // Create passenger threads
    for (int i = 0; i < 10; i++) {
        passenger_ids[i] = i + 1;
        pthread_create(&passenger_threads[i], NULL, passenger_request, (void *)&passenger_ids[i]);
        sleep(1); // Slight delay between requests
    }

    // Wait for all passenger threads to finish
    for (int i = 0; i < 10; i++) {
        pthread_join(passenger_threads[i], NULL);
    }

    // Clean up
    pthread_cancel(elevator_thread);
    pthread_join(elevator_thread, NULL);
    sem_destroy(&elevator_sem);

    return 0;
}