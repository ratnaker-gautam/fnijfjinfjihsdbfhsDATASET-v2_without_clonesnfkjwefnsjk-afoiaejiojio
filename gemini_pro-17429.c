//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Define the maximum number of floors and elevators
#define MAX_FLOORS 10
#define MAX_ELEVATORS 4

// Define the elevator states
#define ELEVATOR_IDLE 0
#define ELEVATOR_MOVING_UP 1
#define ELEVATOR_MOVING_DOWN 2
#define ELEVATOR_DOOR_OPEN 3

pthread_mutex_t elevator_locks[MAX_ELEVATORS];
pthread_mutex_t floor_locks[MAX_FLOORS];
int elevator_states[MAX_ELEVATORS];
int elevator_floors[MAX_ELEVATORS];
int floor_requests[MAX_FLOORS];

void* elevator_thread(void* arg) {
    int elevator_id = (int) arg;

    while (1) {
        pthread_mutex_lock(&elevator_locks[elevator_id]);
        while (elevator_states[elevator_id] == ELEVATOR_IDLE) {
            pthread_cond_wait(&elevator_locks[elevator_id], &elevator_locks[elevator_id]);
        }
        pthread_mutex_unlock(&elevator_locks[elevator_id]);

        int target_floor;

        if (elevator_states[elevator_id] == ELEVATOR_MOVING_UP) {
            // Find the highest floor that has a request
            target_floor = MAX_FLOORS - 1;
            while (target_floor >= 0 && floor_requests[target_floor] == 0) {
                target_floor--;
            }
        } else if (elevator_states[elevator_id] == ELEVATOR_MOVING_DOWN) {
            // Find the lowest floor that has a request
            target_floor = 0;
            while (target_floor < MAX_FLOORS && floor_requests[target_floor] == 0) {
                target_floor++;
            }
        } else {
            // The elevator is opening the door
            sleep(1);
            floor_requests[elevator_floors[elevator_id]] = 0;
            elevator_states[elevator_id] = ELEVATOR_IDLE;
            continue;
        }

        if (target_floor == -1) {
            // There are no more requests, so the elevator goes idle
            elevator_states[elevator_id] = ELEVATOR_IDLE;
            continue;
        }

        // Move the elevator to the target floor
        printf("Elevator %d moving to floor %d\n", elevator_id, target_floor);
        elevator_floors[elevator_id] = target_floor;
        if (elevator_floors[elevator_id] > elevator_floors[elevator_id]) {
            elevator_states[elevator_id] = ELEVATOR_MOVING_UP;
        } else if (elevator_floors[elevator_id] < elevator_floors[elevator_id]) {
            elevator_states[elevator_id] = ELEVATOR_MOVING_DOWN;
        }

        // Wait until the elevator reaches the target floor
        usleep(100000);

        // Open the door and let the passengers off/on
        elevator_states[elevator_id] = ELEVATOR_DOOR_OPEN;
        printf("Elevator %d has arrived at floor %d\n", elevator_id, target_floor);
    }

    return NULL;
}

void* floor_thread(void* arg) {
    int floor_id = (int) arg;

    while (1) {
        // Wait for a passenger to request an elevator
        pthread_mutex_lock(&floor_locks[floor_id]);
        while (floor_requests[floor_id] == 0) {
            pthread_cond_wait(&floor_locks[floor_id], &floor_locks[floor_id]);
        }
        pthread_mutex_unlock(&floor_locks[floor_id]);

        // Find an elevator to service the request
        int elevator_id;
        for (elevator_id = 0; elevator_id < MAX_ELEVATORS; elevator_id++) {
            pthread_mutex_lock(&elevator_locks[elevator_id]);
            if (elevator_states[elevator_id] == ELEVATOR_IDLE) {
                break;
            }
            pthread_mutex_unlock(&elevator_locks[elevator_id]);
        }

        if (elevator_id == MAX_ELEVATORS) {
            // All elevators are busy, so the passenger has to wait
            continue;
        }

        // Send the request to the elevator
        pthread_mutex_lock(&elevator_locks[elevator_id]);
        if (elevator_states[elevator_id] == ELEVATOR_IDLE) {
            elevator_states[elevator_id] = ELEVATOR_MOVING_UP;
            floor_requests[floor_id] = 0;
        }
        pthread_cond_signal(&elevator_locks[elevator_id]);
        pthread_mutex_unlock(&elevator_locks[elevator_id]);
    }

    return NULL;
}

int main() {
    // Initialize the mutexes and condition variables
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        pthread_mutex_init(&elevator_locks[i], NULL);
    }
    for (int i = 0; i < MAX_FLOORS; i++) {
        pthread_mutex_init(&floor_locks[i], NULL);
    }

    // Create the elevator threads
    pthread_t elevator_threads[MAX_ELEVATORS];
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        pthread_create(&elevator_threads[i], NULL, elevator_thread, (void*) i);
    }

    // Create the floor threads
    pthread_t floor_threads[MAX_FLOORS];
    for (int i = 0; i < MAX_FLOORS; i++) {
        pthread_create(&floor_threads[i], NULL, floor_thread, (void*) i);
    }

    // Join the threads
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        pthread_join(elevator_threads[i], NULL);
    }
    for (int i = 0; i < MAX_FLOORS; i++) {
        pthread_join(floor_threads[i], NULL);
    }

    return 0;
}