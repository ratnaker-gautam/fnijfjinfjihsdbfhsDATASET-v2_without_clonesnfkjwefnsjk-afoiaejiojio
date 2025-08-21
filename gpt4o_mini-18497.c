//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_FLOORS 10
#define BUTTONS_LENGTH (MAX_FLOORS + 1) // 0 for ground floor

typedef struct {
    int current_floor;
    int destination_floor;
    bool request_up[MAX_FLOORS];
    bool request_down[MAX_FLOORS];
} Elevator;

void initElevator(Elevator *elevator) {
    elevator->current_floor = 0; // Ground floor
    elevator->destination_floor = -1; // No destination set
    for (int i = 0; i < MAX_FLOORS; i++) {
        elevator->request_up[i] = false;
        elevator->request_down[i] = false;
    }
}

void requestFloor(Elevator *elevator, int floor, bool up) {
    if (floor < 0 || floor >= MAX_FLOORS) {
        printf("Invalid floor: %d\n", floor);
        return;
    }
    if (up) {
        elevator->request_up[floor] = true;
    } else {
        elevator->request_down[floor] = true;
    }
}

void displayStatus(Elevator *elevator) {
    printf("Current Floor: %d\n", elevator->current_floor);
    printf("Destination Floor: %d\n", elevator->destination_floor);
    for (int i = 0; i < MAX_FLOORS; i++) {
        if (elevator->request_up[i]) {
            printf("Request to go UP from floor %d\n", i);
        }
        if (elevator->request_down[i]) {
            printf("Request to go DOWN from floor %d\n", i);
        }
    }
}

void moveToFloor(Elevator *elevator, int floor) {
    if (floor == elevator->current_floor) {
        printf("Elevator is already on floor %d\n", floor);
        return;
    }

    printf("Moving from floor %d to floor %d\n", elevator->current_floor, floor);
    while (elevator->current_floor != floor) {
        elevator->current_floor += (elevator->current_floor < floor) ? 1 : -1;
        printf("Elevator is now on floor %d\n", elevator->current_floor);
        sleep(1); // Simulate the time taken to move between floors
    }

    elevator->destination_floor = -1; // Reset destination after reaching
}

void processRequests(Elevator *elevator) {
    for (int i = 0; i < MAX_FLOORS; i++) {
        if (elevator->current_floor < i && elevator->request_up[i]) {
            elevator->destination_floor = i;
            moveToFloor(elevator, i);
            elevator->request_up[i] = false; // Clear the request
        } else if (elevator->current_floor > i && elevator->request_down[i]) {
            elevator->destination_floor = i;
            moveToFloor(elevator, i);
            elevator->request_down[i] = false; // Clear the request
        }
    }
}

int main() {
    Elevator elevator;
    initElevator(&elevator);

    // Simulation loop
    while (true) {
        displayStatus(&elevator);
        printf("Enter floor number to request (0 to %d, -1 to exit): ", MAX_FLOORS - 1);
        int floorRequest;
        scanf("%d", &floorRequest);

        if (floorRequest == -1) {
            printf("Exiting simulation...\n");
            break;
        }
        
        if (floorRequest < 0 || floorRequest >= MAX_FLOORS) {
            printf("Invalid floor. Please try again.\n");
            continue;
        }

        printf("Requesting to go %s from floor %d\n", 
                (floorRequest > elevator.current_floor) ? "UP" : "DOWN", 
                elevator.current_floor);
        
        requestFloor(&elevator, floorRequest, floorRequest > elevator.current_floor);
        
        // Process requests while the elevator has pending requests
        processRequests(&elevator);
    }

    return 0;
}