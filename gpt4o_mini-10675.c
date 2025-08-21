//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_ELEVATORS 3
#define MAX_FLOORS 10

typedef struct {
    int current_floor;
    bool moving_up;
    int requests[MAX_FLOORS];
    pthread_mutex_t lock;
} Elevator;

Elevator elevators[NUM_ELEVATORS];

void *elevator_routine(void *arg) {
    int elevator_id = *(int *)arg;
    Elevator *elevator = &elevators[elevator_id];

    while (true) {
        pthread_mutex_lock(&elevator->lock);
        for (int floor = 0; floor < MAX_FLOORS; floor++) {
            if (elevator->requests[floor] > 0) {
                elevator->requests[floor]--;
                printf("Elevator %d is moving to floor %d.\n", elevator_id, floor);
                elevator->current_floor = floor;
                sleep(1); // Simulate time taken to move
                break;
            }
        }
        pthread_mutex_unlock(&elevator->lock);
        
        if (elevator->requests[MAX_FLOORS - 1] == 0
            && elevator->requests[0] == 0) {
            sleep(1); // No requests; sleep
        }
    }
    return NULL;
}

void request_elevator(int requested_floor) {
    int chosen_elevator = 0;
    int min_distance = MAX_FLOORS;

    for (int i = 0; i < NUM_ELEVATORS; i++) {
        Elevator *elevator = &elevators[i];
        pthread_mutex_lock(&elevator->lock);
        
        int distance = abs(elevator->current_floor - requested_floor);
        if (distance < min_distance) {
            min_distance = distance;
            chosen_elevator = i;
        }

        pthread_mutex_unlock(&elevator->lock);
    }

    pthread_mutex_lock(&elevators[chosen_elevator].lock);
    elevators[chosen_elevator].requests[requested_floor]++;
    printf("Request for floor %d received. Assigned to Elevator %d\n", requested_floor, chosen_elevator);
    pthread_mutex_unlock(&elevators[chosen_elevator].lock);
}

int main() {
    pthread_t elevator_threads[NUM_ELEVATORS];
    int elevator_ids[NUM_ELEVATORS];

    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].current_floor = 0;
        elevators[i].moving_up = false;
        for (int j = 0; j < MAX_FLOORS; j++) {
            elevators[i].requests[j] = 0;
        }
        pthread_mutex_init(&elevators[i].lock, NULL);
        elevator_ids[i] = i;
        pthread_create(&elevator_threads[i], NULL, elevator_routine, &elevator_ids[i]);
    }

    int request_floor;
    while (1) {
        printf("Enter the floor number (0-%d) to request or -1 to exit: ", MAX_FLOORS - 1);
        scanf("%d", &request_floor);
        
        if (request_floor == -1) {
            break;
        } else if(request_floor >= 0 && request_floor < MAX_FLOORS) {
            request_elevator(request_floor);
        } else {
            printf("Invalid floor number. Please enter a valid floor.\n");
        }
    }

    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_cancel(elevator_threads[i]);
        pthread_join(elevator_threads[i], NULL);
    }

    for (int i = 0; i < NUM_ELEVATORS; i++) {
        pthread_mutex_destroy(&elevators[i].lock);
    }

    printf("Elevator simulation ended.\n");
    return 0;
}