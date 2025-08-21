//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define MAX_FLOORS 10
#define ELEVATOR_CAPACITY 5

typedef struct {
    int current_floor;
    int destination_floor;
    int passengers;
    pthread_mutex_t mutex;
    sem_t semaphores[MAX_FLOORS];
    int floor_requests[MAX_FLOORS];
} Elevator;

void *elevator_run(void *arg) {
    Elevator *elevator = (Elevator *)arg;
    while (1) {
        for (int i = 0; i < MAX_FLOORS; i++) {
            if (elevator->floor_requests[i]) {
                elevator->destination_floor = i;
                printf("Elevator moving from floor %d to floor %d\n", elevator->current_floor, elevator->destination_floor);
                sleep(2); // Simulate time taken to move between floors
                elevator->current_floor = i;
                printf("Elevator reached floor %d\n", elevator->current_floor);
                elevator->floor_requests[i] = 0;
                
                // Simulating passenger entering and exiting
                elevator->passengers = (rand() % (ELEVATOR_CAPACITY + 1)); 
                printf("%d passengers in the elevator.\n", elevator->passengers);
                sleep(1); // Simulate passengers boarding/alighting
            }
        }
    }
}

void request_floor(Elevator *elevator, int floor) {
    if (floor < 0 || floor >= MAX_FLOORS) {
        printf("Invalid floor requested.\n");
        return;
    }
    pthread_mutex_lock(&elevator->mutex);
    elevator->floor_requests[floor] = 1;
    pthread_mutex_unlock(&elevator->mutex);
    printf("Floor %d requested.\n", floor);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Elevator elevator = {.current_floor = 0, .destination_floor = 0, .passengers = 0};
    pthread_t elevator_thread;
    
    pthread_mutex_init(&elevator.mutex, NULL);
    for (int i = 0; i < MAX_FLOORS; i++) {
        sem_init(&elevator.semaphores[i], 0, 0);
        elevator.floor_requests[i] = 0;
    }

    // Start the elevator thread
    pthread_create(&elevator_thread, NULL, elevator_run, (void *)&elevator);

    // Simulate requests from different floors
    sleep(1);
    request_floor(&elevator, 3);
    sleep(2);
    request_floor(&elevator, 7);
    sleep(3);
    request_floor(&elevator, 1);
    sleep(2);
    request_floor(&elevator, 5);
    sleep(5);

    // Join thread before exiting
    pthread_cancel(elevator_thread);
    pthread_join(elevator_thread, NULL);
    
    // Cleaning up resources
    pthread_mutex_destroy(&elevator.mutex);
    for (int i = 0; i < MAX_FLOORS; i++) {
        sem_destroy(&elevator.semaphores[i]);
    }

    printf("Elevator simulation finished.\n");
    return 0;
}