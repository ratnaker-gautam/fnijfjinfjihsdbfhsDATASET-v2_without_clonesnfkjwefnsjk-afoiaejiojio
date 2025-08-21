//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 2
#define MAX_PASSENGERS 10

// Elevator status
typedef enum {
    ELEVATOR_IDLE,
    ELEVATOR_MOVING,
    ELEVATOR_DOOR_OPEN
} elevator_status;

// Elevator direction
typedef enum {
    ELEVATOR_UP,
    ELEVATOR_DOWN
} elevator_direction;

// Passenger status
typedef enum {
    PASSENGER_WAITING,
    PASSENGER_IN_ELEVATOR,
    PASSENGER_LEAVING
} passenger_status;

// Elevator struct
typedef struct {
    int current_floor;
    elevator_status status;
    elevator_direction direction;
    int num_passengers;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} elevator;

// Passenger struct
typedef struct {
    int current_floor;
    int destination_floor;
    passenger_status status;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} passenger;

// Global variables
elevator elevators[NUM_ELEVATORS];
passenger passengers[MAX_PASSENGERS];

// Mutex to protect global variables
pthread_mutex_t global_mutex;

// Initialize elevators
void init_elevators() {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].status = ELEVATOR_IDLE;
        elevators[i].direction = ELEVATOR_UP;
        elevators[i].num_passengers = 0;
        pthread_mutex_init(&elevators[i].mutex, NULL);
        pthread_cond_init(&elevators[i].cond, NULL);
    }
}

// Initialize passengers
void init_passengers() {
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].current_floor = rand() % NUM_FLOORS;
        passengers[i].destination_floor = rand() % NUM_FLOORS;
        passengers[i].status = PASSENGER_WAITING;
        pthread_mutex_init(&passengers[i].mutex, NULL);
        pthread_cond_init(&passengers[i].cond, NULL);
    }
}

// Elevator thread function
void *elevator_thread(void *arg) {
    int elevator_id = (int)arg;

    while (1) {
        // Acquire elevator mutex
        pthread_mutex_lock(&elevators[elevator_id].mutex);

        // Wait until elevator is not idle
        while (elevators[elevator_id].status == ELEVATOR_IDLE) {
            pthread_cond_wait(&elevators[elevator_id].cond, &elevators[elevator_id].mutex);
        }

        // Elevator is moving or door is open
        if (elevators[elevator_id].status == ELEVATOR_MOVING) {
            // Move elevator to next floor
            if (elevators[elevator_id].direction == ELEVATOR_UP) {
                elevators[elevator_id].current_floor++;
            } else {
                elevators[elevator_id].current_floor--;
            }
        } else if (elevators[elevator_id].status == ELEVATOR_DOOR_OPEN) {
            // Open door and let passengers in/out
            sleep(1);

            // Acquire global mutex
            pthread_mutex_lock(&global_mutex);

            // Let passengers in
            for (int i = 0; i < MAX_PASSENGERS; i++) {
                if (passengers[i].status == PASSENGER_WAITING && passengers[i].current_floor == elevators[elevator_id].current_floor) {
                    // Passenger can enter elevator
                    passengers[i].status = PASSENGER_IN_ELEVATOR;
                    elevators[elevator_id].num_passengers++;
                }
            }

            // Let passengers out
            for (int i = 0; i < MAX_PASSENGERS; i++) {
                if (passengers[i].status == PASSENGER_IN_ELEVATOR && passengers[i].destination_floor == elevators[elevator_id].current_floor) {
                    // Passenger can leave elevator
                    passengers[i].status = PASSENGER_LEAVING;
                    elevators[elevator_id].num_passengers--;
                }
            }

            // Release global mutex
            pthread_mutex_unlock(&global_mutex);

            // Close door
            sleep(1);

            // Change elevator status to moving
            elevators[elevator_id].status = ELEVATOR_MOVING;
        }

        // Release elevator mutex
        pthread_mutex_unlock(&elevators[elevator_id].mutex);
    }
}

// Passenger thread function
void *passenger_thread(void *arg) {
    int passenger_id = (int)arg;

    while (1) {
        // Acquire passenger mutex
        pthread_mutex_lock(&passengers[passenger_id].mutex);

        // Wait until passenger is not waiting
        while (passengers[passenger_id].status == PASSENGER_WAITING) {
            pthread_cond_wait(&passengers[passenger_id].cond, &passengers[passenger_id].mutex);
        }

        // Passenger is in elevator or leaving
        if (passengers[passenger_id].status == PASSENGER_IN_ELEVATOR) {
            // Wait until passenger reaches destination floor
            while (passengers[passenger_id].destination_floor != passengers[passenger_id].current_floor) {
                pthread_cond_wait(&passengers[passenger_id].cond, &passengers[passenger_id].mutex);
            }

            // Passenger is leaving elevator
            passengers[passenger_id].status = PASSENGER_LEAVING;
        } else if (passengers[passenger_id].status == PASSENGER_LEAVING) {
            // Passenger has left elevator
            passengers[passenger_id].status = PASSENGER_WAITING;
        }

        // Release passenger mutex
        pthread_mutex_unlock(&passengers[passenger_id].mutex);
    }
}

// Main function
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Initialize elevators and passengers
    init_elevators();
    init_passengers();

    // Create elevator threads
    pthread_t elevator_threads[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_create(&elevator_threads[i], NULL, elevator_thread, (void *)i);
    }

    // Create passenger threads
    pthread_t passenger_threads[MAX_PASSENGERS];
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        pthread_create(&passenger_threads[i], NULL, passenger_thread, (void *)i);
    }

    // Join elevator threads
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_join(elevator_threads[i], NULL);
    }

    // Join passenger threads
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        pthread_join(passenger_threads[i], NULL);
    }

    return 0;
}