//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

// Define the maximum number of floors and elevators.
#define MAX_FLOORS 10
#define MAX_ELEVATORS 5

// Define the states of an elevator.
#define ELEVATOR_IDLE 0
#define ELEVATOR_MOVING 1
#define ELEVATOR_DOOR_OPEN 2

// Define the direction of an elevator.
#define ELEVATOR_UP 1
#define ELEVATOR_DOWN -1

// Define the maximum number of passengers that can fit in an elevator.
#define MAX_PASSENGERS 5

// Define the types of requests that can be made.
#define REQUEST_UP 1
#define REQUEST_DOWN -1

// Define the data structures used to represent elevators and requests.
typedef struct {
    int id;
    int floor;
    int direction;
    int state;
} elevator_t;

typedef struct {
    int floor;
    int direction;
} request_t;

// Define the semaphores used to control access to the elevators and requests.
sem_t elevator_sems[MAX_ELEVATORS];
sem_t request_sem;

// Define the array of elevators.
elevator_t elevators[MAX_ELEVATORS];

// Define the array of requests.
request_t requests[MAX_FLOORS];

// Initialize the elevators.
void elevator_init(elevator_t* elevator, int id) {
    elevator->id = id;
    elevator->floor = 0;
    elevator->direction = ELEVATOR_IDLE;
    elevator->state = ELEVATOR_IDLE;
}

// Initialize the requests.
void request_init(request_t* request, int floor, int direction) {
    request->floor = floor;
    request->direction = direction;
}

// Get the next request to be processed.
request_t* get_next_request() {
    sem_wait(&request_sem);

    request_t* request = NULL;

    for (int i = 0; i < MAX_FLOORS; i++) {
        if (requests[i].direction != ELEVATOR_IDLE) {
            request = &requests[i];
            break;
        }
    }

    sem_post(&request_sem);

    return request;
}

// Process a request.
void process_request(elevator_t* elevator, request_t* request) {
    // Check if the elevator is already at the requested floor.
    if (elevator->floor == request->floor) {
        // Open the door and let the passengers out.
        elevator->state = ELEVATOR_DOOR_OPEN;
        sleep(1);

        // Close the door and start moving in the requested direction.
        elevator->state = ELEVATOR_MOVING;
        elevator->direction = request->direction;
    } else {
        // Move the elevator to the requested floor.
        while (elevator->floor != request->floor) {
            if (elevator->floor < request->floor) {
                elevator->floor++;
            } else {
                elevator->floor--;
            }
        }

        // Open the door and let the passengers out.
        elevator->state = ELEVATOR_DOOR_OPEN;
        sleep(1);

        // Close the door and start moving in the requested direction.
        elevator->state = ELEVATOR_MOVING;
        elevator->direction = request->direction;
    }
}

// Main function.
int main() {
    // Initialize the semaphores.
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        sem_init(&elevator_sems[i], 0, 1);
    }

    sem_init(&request_sem, 0, 1);

    // Initialize the elevators.
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevator_init(&elevators[i], i);
    }

    // Initialize the requests.
    for (int i = 0; i < MAX_FLOORS; i++) {
        request_init(&requests[i], i, ELEVATOR_IDLE);
    }

    // Create a thread for each elevator.
    pthread_t threads[MAX_ELEVATORS];

    for (int i = 0; i < MAX_ELEVATORS; i++) {
        pthread_create(&threads[i], NULL, (void*)process_request, &elevators[i]);
    }

    // Main loop.
    while (1) {
        // Get the next request.
        request_t* request = get_next_request();

        // If there is no request, then wait for one.
        if (request == NULL) {
            continue;
        }

        // Find an elevator to process the request.
        int elevator_id = -1;

        for (int i = 0; i < MAX_ELEVATORS; i++) {
            if (elevators[i].state == ELEVATOR_IDLE) {
                elevator_id = i;
                break;
            }
        }

        // If there is no elevator available, then wait for one.
        if (elevator_id == -1) {
            continue;
        }

        // Process the request.
        process_request(&elevators[elevator_id], request);
    }

    // Join the threads.
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the semaphores.
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        sem_destroy(&elevator_sems[i]);
    }

    sem_destroy(&request_sem);

    return 0;
}