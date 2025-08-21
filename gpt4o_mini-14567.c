//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_FLOORS 10
#define ELEVATOR_CAPACITY 5

typedef struct {
    int current_floor;
    int destination_floor;
    int passengers[ELEVATOR_CAPACITY];
    int passenger_count;
    sem_t elevator_sem;
} Elevator;

void* elevator_function(void* arg) {
    Elevator* elevator = (Elevator*)arg;

    while (1) {
        sem_wait(&elevator->elevator_sem);

        for (int i = 0; i < elevator->passenger_count; i++) {
            printf("Elevator on floor %d.\n", elevator->current_floor);
            sleep(1); // Simulate time to travel

            if (elevator->current_floor == elevator->destination_floor) {
                printf("Passenger %d has exited on floor %d.\n", elevator->passengers[i], elevator->current_floor);
                elevator->passenger_count--;
                for (int j = i; j < elevator->passenger_count; j++) {
                    elevator->passengers[j] = elevator->passengers[j + 1];
                }
                i--; // Stay in the loop to check next passenger
            }
        }

        if (elevator->passenger_count == 0) {
            printf("Elevator is idle.\n");
        } else {
            elevator->current_floor = 
                elevator->destination_floor; // Move to last passenger destination
        }

        sleep(1); // Simulate time between trips
    }

    return NULL;
}

void request_elevator(Elevator* elevator, int passenger_id, int destination_floor) {
    if (elevator->passenger_count < ELEVATOR_CAPACITY) {
        elevator->passengers[elevator->passenger_count++] = passenger_id;
        elevator->destination_floor = destination_floor;
        printf("Passenger %d has requested the elevator to floor %d.\n",
               passenger_id, destination_floor);
        sem_post(&elevator->elevator_sem);
    } else {
        printf("Elevator is at full capacity! Passenger %d cannot board.\n", passenger_id);
    }
}

int main() {
    Elevator elevator = {0, 0, {0}, 0, {}};
    sem_init(&elevator.elevator_sem, 0, 0);

    pthread_t elevator_thread;
    pthread_create(&elevator_thread, NULL, elevator_function, (void*)&elevator);

    int passenger_id = 1;

    while (1) {
        int destination_floor = rand() % MAX_FLOORS;
        request_elevator(&elevator, passenger_id++, destination_floor);
        sleep(2); // Time between requests
    }

    pthread_join(elevator_thread, NULL);
    sem_destroy(&elevator.elevator_sem);
    return 0;
}