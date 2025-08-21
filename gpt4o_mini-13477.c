//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_FLOORS 10
#define MAX_CAPACITY 5

typedef struct {
    int current_floor;
    int direction; // 1 for up, -1 for down
    int passengers;
} Elevator;

Elevator elevator;
sem_t passenger_count_sem;

void* elevator_function(void* arg) {
    while (1) {
        // Simulate elevator movement
        if (elevator.direction == 1 && elevator.current_floor < MAX_FLOORS - 1) {
            elevator.current_floor++;
        } else if (elevator.direction == -1 && elevator.current_floor > 0) {
            elevator.current_floor--;
        } else {
            elevator.direction = -elevator.direction; // Change direction
        }

        printf("Elevator is on floor %d, moving %s\n", elevator.current_floor, 
               elevator.direction == 1 ? "up" : "down");
        usleep(500000); // Sleep for half a second

        // Simulate picking up and dropping off passengers
        if (elevator.passengers > 0 || (rand() % 2 == 0 && elevator.passengers < MAX_CAPACITY)) {
            if (elevator.direction == 1) {
                printf("Elevator on floor %d is picking up a passenger!\n", elevator.current_floor);
                sem_wait(&passenger_count_sem);
                elevator.passengers++;
                sem_post(&passenger_count_sem);
            } else {
                if (elevator.passengers > 0) {
                    printf("Elevator on floor %d is dropping off a passenger!\n", elevator.current_floor);
                    sem_wait(&passenger_count_sem);
                    elevator.passengers--;
                    sem_post(&passenger_count_sem);
                }
            }
        }
    }
}

void* passenger_function(void* arg) {
    int floor_id = *((int*)arg);
    while (1) {
        sleep(rand() % 5 + 1); // Passengers wait randomly
        printf("Passenger on floor %d is waiting for the elevator...\n", floor_id);
        usleep(100000); // Passenger waits for elevator arrival
        printf("Passenger from floor %d boards the elevator!\n", floor_id);
        sem_wait(&passenger_count_sem);
        elevator.passengers++;
        sem_post(&passenger_count_sem);
        sleep(rand() % 3 + 1); // Passenger does random intervals before getting off
        sem_wait(&passenger_count_sem);
        elevator.passengers--;
        sem_post(&passenger_count_sem);
        printf("Passenger from floor %d has exited the elevator.\n", floor_id);
    }
}

int main() {
    srand(time(NULL));
    elevator.current_floor = 0;
    elevator.direction = 1; // Start going up
    elevator.passengers = 0;

    sem_init(&passenger_count_sem, 0, 1); // Initialize semaphore

    pthread_t elevator_thread;
    pthread_create(&elevator_thread, NULL, elevator_function, NULL);

    pthread_t passenger_threads[MAX_FLOORS];
    int floor_ids[MAX_FLOORS];
    
    for (int i = 0; i < MAX_FLOORS; i++) {
        floor_ids[i] = i; // Initialize floor ids
        pthread_create(&passenger_threads[i], NULL, passenger_function, &floor_ids[i]);
    }

    pthread_join(elevator_thread, NULL);
    for (int i = 0; i < MAX_FLOORS; i++) {
        pthread_join(passenger_threads[i], NULL);
    }

    sem_destroy(&passenger_count_sem);

    return 0;
}