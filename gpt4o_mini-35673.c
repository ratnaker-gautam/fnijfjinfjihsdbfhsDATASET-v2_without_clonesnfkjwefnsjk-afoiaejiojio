//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <semaphore.h>

#define NUM_ELEVATORS 3
#define NUM_FLOORS 10
#define MAX_REQUESTS 20

sem_t request_sem;

typedef struct {
    int id;
    int current_floor;
    int direction; // 1 for up, -1 for down, 0 for idle
} Elevator;

typedef struct {
    int floor;
    int direction; // 1 for up, -1 for down
} Request;

Request requests[MAX_REQUESTS];
int request_count = 0;
pthread_mutex_t request_mutex = PTHREAD_MUTEX_INITIALIZER;

// Function to simulate elevator movement
void *elevator_run(void *arg) {
    Elevator *elevator = (Elevator *)arg;
    
    while (1) {
        // Wait for request to process
        sem_wait(&request_sem);

        pthread_mutex_lock(&request_mutex);
        if (request_count > 0) {
            Request req = requests[--request_count];
            pthread_mutex_unlock(&request_mutex);

            elevator->direction = req.direction;
            printf("Elevator %d moving from floor %d to floor %d\n", elevator->id, elevator->current_floor, req.floor);

            while (elevator->current_floor != req.floor) {
                elevator->current_floor += elevator->direction;
                sleep(1);
                printf("Elevator %d at floor %d\n", elevator->id, elevator->current_floor);
            }

            elevator->direction = 0;
            printf("Elevator %d arrived at floor %d\n", elevator->id, elevator->current_floor);
            sleep(1); // Simulate waiting
        } else {
            pthread_mutex_unlock(&request_mutex);
            sleep(1); // No requests available, wait
        }
    }
}

// Function to add a request
void add_request(int floor, int direction) {
    pthread_mutex_lock(&request_mutex);
    if (request_count < MAX_REQUESTS) {
        requests[request_count++] = (Request){.floor = floor, .direction = direction};
        printf("Request added: Floor %d, Direction %s\n", floor, direction == 1 ? "Up" : "Down");
        sem_post(&request_sem);
    }
    pthread_mutex_unlock(&request_mutex);
}

// Function to generate random requests
void *request_generator(void *arg) {
    srand(time(NULL));
    for (int i = 0; i < 50; i++) {
        int floor = rand() % NUM_FLOORS;
        int direction = (rand() % 2 == 0) ? 1 : -1;
        if (floor == 0) direction = 1; // No down requests from the ground floor
        if (floor == NUM_FLOORS - 1) direction = -1; // No up requests from the top floor
        add_request(floor, direction);
        sleep(rand() % 3); // Random delay between requests
    }
    return NULL;
}

int main(void) {
    pthread_t elevators[NUM_ELEVATORS];
    pthread_t request_thread;

    // Initialize semaphore
    sem_init(&request_sem, 0, 0);

    // Starting elevators
    Elevator elevators_data[NUM_ELEVATORS];
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators_data[i].id = i + 1;
        elevators_data[i].current_floor = 0;
        elevators_data[i].direction = 0; // Start idle
        pthread_create(&elevators[i], NULL, elevator_run, &elevators_data[i]);
    }

    // Starting request generator
    pthread_create(&request_thread, NULL, request_generator, NULL);

    // Wait for threads to finish (they actually won't, but for good practice)
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_join(elevators[i], NULL);
    }
    pthread_join(request_thread, NULL);

    // Cleanup
    sem_destroy(&request_sem);
    pthread_mutex_destroy(&request_mutex);
    return 0;
}