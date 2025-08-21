//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2

typedef struct {
    int current_floor;
    bool is_moving;
    pthread_mutex_t lock;
} elevator_t;

typedef struct {
    int floor;
    bool is_up;
} request_t;

// Array of elevators
elevator_t elevators[NUM_ELEVATORS];

// Queue of requests
request_t request_queue[NUM_FLOORS][2]; // 2 queues, one for up requests and one for down requests

// Mutex to protect the request queue
pthread_mutex_t request_queue_lock;

// Condition variable to signal when a new request has been added to the queue
pthread_cond_t request_queue_cv;

void *elevator_thread(void *arg) {
    elevator_t *elevator = (elevator_t *)arg;

    while (true) {
        // Wait for a request
        pthread_mutex_lock(&request_queue_lock);
        while (request_queue[elevator->current_floor][elevator->is_moving].floor == -1) {
            pthread_cond_wait(&request_queue_cv, &request_queue_lock);
        }

        // Get the request
        request_t request = request_queue[elevator->current_floor][elevator->is_moving];

        // Remove the request from the queue
        request_queue[elevator->current_floor][elevator->is_moving].floor = -1;

        pthread_mutex_unlock(&request_queue_lock);

        // Move the elevator to the requested floor
        while (elevator->current_floor != request.floor) {
            if (request.floor > elevator->current_floor) {
                elevator->current_floor++;
            } else {
                elevator->current_floor--;
            }

            // Simulate the elevator moving
            printf("Elevator %d is moving to floor %d\n", elevator->current_floor, request.floor);
            sleep(1);
        }

        // Open the elevator doors
        printf("Elevator %d is now on floor %d\n", elevator->current_floor, request.floor);

        // Wait for the passenger to get on or off the elevator
        sleep(2);

        // Close the elevator doors
        printf("Elevator %d is now leaving floor %d\n", elevator->current_floor, request.floor);
    }
}

int main() {
    // Initialize the elevators
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].is_moving = false;
        pthread_mutex_init(&elevators[i].lock, NULL);
    }

    // Initialize the request queue
    for (int i = 0; i < NUM_FLOORS; i++) {
        for (int j = 0; j < 2; j++) {
            request_queue[i][j].floor = -1;
        }
    }

    // Initialize the request queue lock and condition variable
    pthread_mutex_init(&request_queue_lock, NULL);
    pthread_cond_init(&request_queue_cv, NULL);

    // Create the elevator threads
    pthread_t elevator_threads[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_create(&elevator_threads[i], NULL, elevator_thread, &elevators[i]);
    }

    // Main loop
    while (true) {
        // Get a request from the user
        int floor;
        bool is_up;
        printf("Enter the floor you want to go to: ");
        scanf("%d", &floor);
        printf("Are you going up (1) or down (0)? ");
        scanf("%d", &is_up);

        // Add the request to the queue
        pthread_mutex_lock(&request_queue_lock);
        request_queue[floor][is_up].floor = floor;
        pthread_mutex_unlock(&request_queue_lock);

        // Signal the condition variable to wake up the elevator threads
        pthread_cond_signal(&request_queue_cv);
    }

    // Join the elevator threads
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_join(elevator_threads[i], NULL);
    }

    return 0;
}