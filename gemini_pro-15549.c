//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

// Define the maximum number of floors and elevators
#define MAX_FLOORS 10
#define MAX_ELEVATORS 5

// Define the states of an elevator
#define ELEVATOR_IDLE 0
#define ELEVATOR_MOVING_UP 1
#define ELEVATOR_MOVING_DOWN 2

// Define the types of requests
#define REQUEST_UP 0
#define REQUEST_DOWN 1

// Define the maximum number of requests that can be queued
#define MAX_REQUESTS 100

// Define the structure of a request
typedef struct request {
    int floor;
    int type;
} request_t;

// Define the structure of an elevator
typedef struct elevator {
    int id;
    int state;
    int current_floor;
    request_t requests[MAX_REQUESTS];
    int num_requests;
    pthread_mutex_t lock;
    sem_t semaphore;
} elevator_t;

// Define the global variables
elevator_t elevators[MAX_ELEVATORS];
request_t requests[MAX_REQUESTS];
int num_requests;
pthread_mutex_t lock;

// Function to initialize the elevator simulation
void init_simulation() {
    // Initialize the elevators
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].id = i;
        elevators[i].state = ELEVATOR_IDLE;
        elevators[i].current_floor = 0;
        elevators[i].num_requests = 0;
        pthread_mutex_init(&elevators[i].lock, NULL);
        sem_init(&elevators[i].semaphore, 0, 0);
    }

    // Initialize the requests
    num_requests = 0;
}

// Function to add a request to the queue
void add_request(int floor, int type) {
    // Lock the global lock
    pthread_mutex_lock(&lock);

    // Add the request to the queue
    requests[num_requests].floor = floor;
    requests[num_requests].type = type;
    num_requests++;

    // Unlock the global lock
    pthread_mutex_unlock(&lock);
}

// Function to get the next request for an elevator
request_t get_next_request(elevator_t * elevator) {
    // Lock the elevator's lock
    pthread_mutex_lock(&elevator->lock);

    // Get the next request from the queue
    request_t request = elevator->requests[elevator->num_requests - 1];

    // Remove the request from the queue
    elevator->num_requests--;

    // Unlock the elevator's lock
    pthread_mutex_unlock(&elevator->lock);

    return request;
}

// Function to move an elevator up one floor
void move_elevator_up(elevator_t * elevator) {
    // Lock the elevator's lock
    pthread_mutex_lock(&elevator->lock);

    // Move the elevator up one floor
    elevator->current_floor++;

    // Unlock the elevator's lock
    pthread_mutex_unlock(&elevator->lock);
}

// Function to move an elevator down one floor
void move_elevator_down(elevator_t * elevator) {
    // Lock the elevator's lock
    pthread_mutex_lock(&elevator->lock);

    // Move the elevator down one floor
    elevator->current_floor--;

    // Unlock the elevator's lock
    pthread_mutex_unlock(&elevator->lock);
}

// Function to simulate an elevator
void * simulate_elevator(void * arg) {
    // Get the elevator's ID
    int id = (int) arg;

    // Get the elevator
    elevator_t * elevator = &elevators[id];

    while (1) {
        // Wait for a request
        sem_wait(&elevator->semaphore);

        // Get the next request
        request_t request = get_next_request(elevator);

        // Move the elevator to the request's floor
        if (request.type == REQUEST_UP) {
            while (elevator->current_floor < request.floor) {
                move_elevator_up(elevator);
            }
        } else if (request.type == REQUEST_DOWN) {
            while (elevator->current_floor > request.floor) {
                move_elevator_down(elevator);
            }
        }

        // Open the elevator doors
        printf("Elevator %d is now open on floor %d\n", elevator->id, elevator->current_floor);

        // Wait for a few seconds
        sleep(2);

        // Close the elevator doors
        printf("Elevator %d is now closed on floor %d\n", elevator->id, elevator->current_floor);
    }

    return NULL;
}

// Function to run the elevator simulation
void run_simulation() {
    // Initialize the simulation
    init_simulation();

    // Create the elevator threads
    pthread_t threads[MAX_ELEVATORS];
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        pthread_create(&threads[i], NULL, simulate_elevator, (void *) i);
    }

    // Add some requests to the queue
    add_request(3, REQUEST_UP);
    add_request(7, REQUEST_DOWN);
    add_request(2, REQUEST_UP);

    // Join the elevator threads
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        pthread_join(threads[i], NULL);
    }
}

// Main function
int main() {
    // Run the elevator simulation
    run_simulation();

    return 0;
}