//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define MAX_FLOORS 10
#define ELEVATOR_CAPACITY 5

typedef struct {
    int current_floor;
    int destination_floor;
    int passengers;
} Elevator;

Elevator elevator;

sem_t elevator_sem;

void* elevator_thread(void* arg) {
    while (1) {
        sem_wait(&elevator_sem);
        if (elevator.passengers > 0) {
            if (elevator.current_floor < elevator.destination_floor) {
                elevator.current_floor++;
            } else if (elevator.current_floor > elevator.destination_floor) {
                elevator.current_floor--;
            }
            printf("Elevator is moving to floor %d\n", elevator.current_floor);
            sleep(1);
        } else {
            printf("Elevator is idle at floor %d\n", elevator.current_floor);
        }
        sem_post(&elevator_sem);
        sleep(1);
    }
    return NULL;
}

void request_elevator(int floor, int passengers) {
    sem_wait(&elevator_sem);
    if (elevator.passengers + passengers <= ELEVATOR_CAPACITY) {
        elevator.destination_floor = floor;
        elevator.passengers += passengers;
        printf("Request received: %d passengers to floor %d\n", passengers, floor);
    } else {
        printf("Elevator is full, cannot take more passengers.\n");
    }
    sem_post(&elevator_sem);
}

void* user_thread(void* arg) {
    int floor = rand() % MAX_FLOORS;
    int passengers = (rand() % ELEVATOR_CAPACITY) + 1;
    
    request_elevator(floor, passengers);
    
    return NULL;
}

int main() {
    pthread_t elevator_tid;
    pthread_t users[10];
    elevator.current_floor = 0;
    elevator.passengers = 0;
    elevator.destination_floor = -1;

    sem_init(&elevator_sem, 0, 1);

    // Create the elevator thread
    pthread_create(&elevator_tid, NULL, elevator_thread, NULL);

    // Simulate user requests
    for (int i = 0; i < 10; i++) {
        sleep(rand() % 3);
        pthread_create(&users[i], NULL, user_thread, NULL);
    }

    // Wait for user threads to finish
    for (int i = 0; i < 10; i++) {
        pthread_join(users[i], NULL);
    }

    // Clean up
    pthread_cancel(elevator_tid);
    pthread_join(elevator_tid, NULL);
    sem_destroy(&elevator_sem);

    return 0;
}