//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: shocked
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

// Elevator struct
typedef struct Elevator {
    int id;
    int current_floor;
    int destination_floor;
    int direction; // 1 for up, -1 for down
    int passengers;
} Elevator;

// Shared variables
Elevator elevators[5]; // Array of 5 elevators
sem_t elevator_mutex; // Mutex to protect shared variables
sem_t floor_mutexes[10]; // Array of mutexes to protect each floor

// Passenger struct
typedef struct Passenger {
    int id;
    int start_floor;
    int destination_floor;
} Passenger;

// Passenger queue
Passenger passengers[100]; // Array of 100 passengers
int passenger_count = 0; // Number of passengers in the queue

// Thread functions
void* elevator_thread(void*);
void* passenger_thread(void*);

// Main function
int main() {
    // Initialize elevators
    for (int i = 0; i < 5; i++) {
        elevators[i].id = i;
        elevators[i].current_floor = 1;
        elevators[i].destination_floor = 0;
        elevators[i].direction = 1;
        elevators[i].passengers = 0;
    }

    // Initialize semaphores
    sem_init(&elevator_mutex, 0, 1);
    for (int i = 0; i < 10; i++) {
        sem_init(&floor_mutexes[i], 0, 1);
    }

    // Create elevator threads
    pthread_t elevator_tids[5];
    for (int i = 0; i < 5; i++) {
        pthread_create(&elevator_tids[i], NULL, elevator_thread, (void*)&elevators[i]);
    }

    // Create passenger threads
    pthread_t passenger_tids[100];
    for (int i = 0; i < 100; i++) {
        passengers[i].id = i;
        passengers[i].start_floor = rand() % 10 + 1;
        passengers[i].destination_floor = rand() % 10 + 1;
        pthread_create(&passenger_tids[i], NULL, passenger_thread, (void*)&passengers[i]);
    }

    // Join elevator threads
    for (int i = 0; i < 5; i++) {
        pthread_join(elevator_tids[i], NULL);
    }

    // Join passenger threads
    for (int i = 0; i < 100; i++) {
        pthread_join(passenger_tids[i], NULL);
    }

    // Destroy semaphores
    sem_destroy(&elevator_mutex);
    for (int i = 0; i < 10; i++) {
        sem_destroy(&floor_mutexes[i]);
    }

    return 0;
}

// Elevator thread function
void* elevator_thread(void* arg) {
    Elevator* elevator = (Elevator*)arg;

    while (1) {
        // Wait for elevator to reach its destination floor
        sem_wait(&floor_mutexes[elevator->destination_floor]);
        elevator->current_floor = elevator->destination_floor;
        sem_post(&floor_mutexes[elevator->destination_floor]);

        // Load passengers from the current floor
        sem_wait(&elevator_mutex);
        while (elevator->passengers < 10 && passenger_count > 0) {
            for (int i = 0; i < 100; i++) {
                if (passengers[i].start_floor == elevator->current_floor && passengers[i].destination_floor != elevator->current_floor) {
                    passengers[i].start_floor = -1; // Mark passenger as loaded
                    elevator->passengers++;
                    passenger_count--;
                }
            }
        }
        sem_post(&elevator_mutex);

        // Unload passengers at the current floor
        sem_wait(&elevator_mutex);
        while (elevator->passengers > 0) {
            for (int i = 0; i < 100; i++) {
                if (passengers[i].destination_floor == elevator->current_floor) {
                    passengers[i].destination_floor = -1; // Mark passenger as unloaded
                    elevator->passengers--;
                }
            }
        }
        sem_post(&elevator_mutex);

        // Choose a new destination floor
        int min_floor = -1;
        int min_distance = 1000;
        for (int i = 0; i < 100; i++) {
            if (passengers[i].start_floor != -1 && passengers[i].destination_floor != -1) {
                int distance = abs(passengers[i].start_floor - elevator->current_floor) + abs(passengers[i].destination_floor - passengers[i].start_floor);
                if (distance < min_distance) {
                    min_floor = passengers[i].destination_floor;
                    min_distance = distance;
                }
            }
        }
        if (min_floor != -1) {
            elevator->destination_floor = min_floor;
        } else {
            elevator->destination_floor = 1;
        }

        // Determine the direction of the elevator
        if (elevator->destination_floor > elevator->current_floor) {
            elevator->direction = 1;
        } else if (elevator->destination_floor < elevator->current_floor) {
            elevator->direction = -1;
        }

        // Move the elevator one floor
        sem_wait(&floor_mutexes[elevator->current_floor + elevator->direction]);
        elevator->current_floor += elevator->direction;
        sem_post(&floor_mutexes[elevator->current_floor + elevator->direction]);
    }

    return NULL;
}

// Passenger thread function
void* passenger_thread(void* arg) {
    Passenger* passenger = (Passenger*)arg;

    // Wait for elevator to arrive at the start floor
    sem_wait(&floor_mutexes[passenger->start_floor]);

    // Wait for elevator to load passenger
    while (passenger->start_floor != -1) {
        // Check if the elevator is at the current floor and has space for the passenger
        for (int i = 0; i < 5; i++) {
            if (elevators[i].current_floor == passenger->start_floor && elevators[i].passengers < 10) {
                // Ask the elevator to load the passenger
                sem_wait(&elevator_mutex);
                elevators[i].passengers++;
                passenger->start_floor = -1; // Mark passenger as loaded
                sem_post(&elevator_mutex);

                break;
            }
        }

        // If no elevator is available, wait for a short time
        if (passenger->start_floor != -1) {
            usleep(1000);
        }
    }

    // Wait for elevator to arrive at the destination floor
    sem_wait(&floor_mutexes[passenger->destination_floor]);

    // Wait for elevator to unload passenger
    while (passenger->destination_floor != -1) {
        // Check if the elevator is at the current floor and has the passenger on board
        for (int i = 0; i < 5; i++) {
            if (elevators[i].current_floor == passenger->destination_floor && elevators[i].passengers > 0) {
                // Ask the elevator to unload the passenger
                sem_wait(&elevator_mutex);
                elevators[i].passengers--;
                passenger->destination_floor = -1; // Mark passenger as unloaded
                sem_post(&elevator_mutex);

                break;
            }
        }

        // If no elevator is available, wait for a short time
        if (passenger->destination_floor != -1) {
            usleep(1000);
        }
    }

    sem_post(&floor_mutexes[passenger->destination_floor]);

    return NULL;
}