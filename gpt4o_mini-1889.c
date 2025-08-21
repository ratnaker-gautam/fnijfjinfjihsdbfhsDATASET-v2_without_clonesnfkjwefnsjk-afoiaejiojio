//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 5

typedef struct {
    int current_floor;
    int target_floor;
    int passengers;
} Elevator;

void* run_elevator(void* param) {
    Elevator* elevator = (Elevator*) param;
    while (1) {
        // Move the elevator to the target floor
        if (elevator->current_floor < elevator->target_floor) {
            printf("Elevator moving up from floor %d...\n", elevator->current_floor);
            sleep(1); // Simulating the time taken to move
            elevator->current_floor++;
        } else if (elevator->current_floor > elevator->target_floor) {
            printf("Elevator moving down from floor %d...\n", elevator->current_floor);
            sleep(1);
            elevator->current_floor--;
        } else {
            printf("Elevator has arrived at floor %d.\n", elevator->current_floor);
            // Unload passengers and update target
            elevator->passengers = 0; // All passengers exit
            printf("All passengers have exited the elevator on floor %d.\n", elevator->current_floor);
            elevator->target_floor = -1; // Set target to an invalid floor
        }
        
        // Check if there are requests
        if (elevator->target_floor == -1) {
            printf("Waiting for a passenger to call the elevator...\n");
            sleep(2); // Simulate waiting time for a new request
            // Simulate a new target floor request (randomly generated)
            elevator->target_floor = rand() % MAX_FLOORS;
            printf("New target floor requested: %d\n", elevator->target_floor);
        }
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    
    Elevator elevator = {0, -1, 0}; // Starting on floor 0, no target, no passengers
    pthread_t elevator_thread;

    // Create elevator thread
    if (pthread_create(&elevator_thread, NULL, run_elevator, (void*)&elevator) != 0) {
        fprintf(stderr, "Error creating elevator thread\n");
        return 1;
    }

    // Main simulation control
    char command;
    while (1) {
        printf("Press 'a' to add a passenger, or 'q' to quit: ");
        command = getchar();
        getchar(); // To consume the newline character

        if (command == 'a') {
            if (elevator.passengers < MAX_PASSENGERS) {
                elevator.passengers++;
                printf("Passenger entered the elevator. Total: %d\n", elevator.passengers);
            } else {
                printf("Elevator is full. No more passengers can enter.\n");
            }
        } else if (command == 'q') {
            break; // Exit the loop and terminate the program
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }

    // Cleanup
    pthread_cancel(elevator_thread);
    pthread_join(elevator_thread, NULL);
    
    printf("Elevator simulation ended. Thank you!\n");
    return 0;
}