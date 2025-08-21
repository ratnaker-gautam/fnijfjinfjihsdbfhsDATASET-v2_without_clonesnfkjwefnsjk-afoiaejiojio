//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_FLOORS 10
#define ELEVATOR_CAPACITY 5

typedef struct {
    int current_floor;
    int requested_floors[MAX_FLOORS];
    int num_requests;
} Elevator;

void initialize_elevator(Elevator* elevator) {
    elevator->current_floor = 0;
    elevator->num_requests = 0;
    for(int i = 0; i < MAX_FLOORS; i++) {
        elevator->requested_floors[i] = 0;
    }
}

void request_floor(Elevator* elevator, int floor) {
    if(floor < 0 || floor >= MAX_FLOORS) {
        printf("Invalid floor selected!\n");
        return;
    }
    if(elevator->num_requests < ELEVATOR_CAPACITY) {
        elevator->requested_floors[elevator->num_requests] = floor;
        elevator->num_requests++;
        printf("Floor %d requested successfully.\n", floor);
    } else {
        printf("Elevator at capacity! Cannot take more requests.\n");
    }
}

void service_requests(Elevator* elevator) {
    while(elevator->num_requests > 0) {
        int target_floor = elevator->requested_floors[0];

        // Move to the requested floor
        while(elevator->current_floor != target_floor) {
            if(elevator->current_floor < target_floor) {
                elevator->current_floor++;
            } else {
                elevator->current_floor--;
            }
            printf("Elevator moving... Current Floor: %d\n", elevator->current_floor);
            sleep(1); // Simulated time to move to the next floor
        }

        printf("Arrived at Floor %d\n", elevator->current_floor);
        
        // Remove the serviced request
        for (int i = 1; i < elevator->num_requests; i++) {
            elevator->requested_floors[i - 1] = elevator->requested_floors[i];
        }
        elevator->num_requests--;
    }
    printf("No more requests to service.\n");
}

void display_status(Elevator* elevator) {
    printf("Current Floor: %d\n", elevator->current_floor);
    printf("Pending Requests: ");
    for(int i = 0; i < elevator->num_requests; i++) {
        printf("%d ", elevator->requested_floors[i]);
    }
    printf("\n");
}

int main() {
    Elevator elevator;
    initialize_elevator(&elevator);

    int choice, floor;

    while(true) {
        printf("\n=== Elevator Simulation ===\n");
        display_status(&elevator);
        printf("1. Request Floor\n");
        printf("2. Service Requests\n");
        printf("3. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter floor to request (0-%d): ", MAX_FLOORS - 1);
                scanf("%d", &floor);
                request_floor(&elevator, floor);
                break;
            case 2:
                service_requests(&elevator);
                break;
            case 3:
                printf("Exiting the Elevator Simulation.\n");
                exit(0);
            default:
                printf("Invalid choice! Please enter again.\n");
        }
    }

    return 0;
}