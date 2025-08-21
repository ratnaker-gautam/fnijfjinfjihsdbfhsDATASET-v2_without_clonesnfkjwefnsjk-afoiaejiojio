//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <stdbool.h>
#include <semaphore.h>

#define MAX_FLOORS 10
#define MAX_REQUESTS 50

typedef struct {
    int current_floor;
    bool direction;  // true for up, false for down
} Elevator;

typedef struct {
    int floor;
    bool direction;
} Request;

Request requests[MAX_REQUESTS];
int request_count = 0;
sem_t request_sem;
Elevator elevator = {0, true};

void* request_handler(void* arg) {
    while (true) {
        int floor;
        char dir;
        printf("\nEnter floor (0-%d) to call elevator, or -1 to exit: ", MAX_FLOORS - 1);
        scanf("%d", &floor);
        if (floor == -1) {
            printf("Exiting...\n");
            exit(0);
        }
        printf("Enter direction (u/d): ");
        scanf(" %c", &dir);
        
        if (floor < 0 || floor >= MAX_FLOORS || (dir != 'u' && dir != 'd')) {
            printf("Invalid input! Please try again.\n");
            continue;
        }
        
        sem_wait(&request_sem);
        requests[request_count++] = (Request){floor, dir == 'u'};
        sem_post(&request_sem);
    }
    return NULL;
}

void move_elevator(int target_floor) {
    if (elevator.current_floor < target_floor) {
        elevator.direction = true;
        while (elevator.current_floor < target_floor) {
            printf("Elevator moving up: Floor %d...\n", ++elevator.current_floor);
            sleep(1); // Simulate time taken to move to next floor
        }
    } else if (elevator.current_floor > target_floor) {
        elevator.direction = false;
        while (elevator.current_floor > target_floor) {
            printf("Elevator moving down: Floor %d...\n", --elevator.current_floor);
            sleep(1);
        }
    }
    printf("Elevator arrived at Floor %d\n", elevator.current_floor);
}

void* elevator_controller(void* arg) {
    while (true) {
        if (request_count > 0) {
            sem_wait(&request_sem);
            Request req = requests[--request_count];
            sem_post(&request_sem);
            move_elevator(req.floor);
        } else {
            sleep(1); // No requests, wait a bit before checking again
        }
    }
    return NULL;
}

int main() {
    pthread_t request_thread, elevator_thread;
    
    sem_init(&request_sem, 0, 1);
    
    // Create threads for requests and elevator control
    pthread_create(&request_thread, NULL, request_handler, NULL);
    pthread_create(&elevator_thread, NULL, elevator_controller, NULL);
    
    // Join threads (they won't terminate, so we won't actually reach here)
    pthread_join(request_thread, NULL);
    pthread_join(elevator_thread, NULL);
    
    sem_destroy(&request_sem);
    return 0;
}