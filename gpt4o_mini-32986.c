//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_FLOORS 10

typedef struct {
    int currentFloor;
    bool movingUp; // true for up, false for down
} Elevator;

typedef struct {
    Elevator elevator;
    bool floors[MAX_FLOORS];
} Building;

void initializeBuilding(Building* building) {
    building->elevator.currentFloor = 0;
    building->elevator.movingUp = true;
    for (int i = 0; i < MAX_FLOORS; i++) {
        building->floors[i] = false;
    }
}

void printBuildingState(const Building* building) {
    printf("Elevator is on floor %d, ", building->elevator.currentFloor);
    printf("moving %s.\n", building->elevator.movingUp ? "up" : "down");
    printf("Requested floors: ");
    for (int i = 0; i < MAX_FLOORS; i++) {
        if (building->floors[i]) {
            printf("%d ", i);
        }
    }
    printf("\n\n");
}

void requestFloor(Building* building, int floor) {
    if (floor >= 0 && floor < MAX_FLOORS) {
        building->floors[floor] = true;
        printf("Floor %d has been requested.\n", floor);
    } else {
        printf("Invalid floor request: %d\n", floor);
    }
}

void moveElevator(Building* building) {
    if (building->floors[building->elevator.currentFloor]) {
        printf("Elevator arrived at floor %d.\n", building->elevator.currentFloor);
        building->floors[building->elevator.currentFloor] = false;
        return;
    }

    if (building->elevator.movingUp) {
        if (building->elevator.currentFloor < MAX_FLOORS - 1) {
            building->elevator.currentFloor++;
            for (int i = building->elevator.currentFloor + 1; i < MAX_FLOORS; i++) {
                if (building->floors[i]) {
                    return; // Stop if there's a request above
                }
            }
        } else {
            building->elevator.movingUp = false; // Change direction at the top
        }
    } else {
        if (building->elevator.currentFloor > 0) {
            building->elevator.currentFloor--;
            for (int i = building->elevator.currentFloor - 1; i >= 0; i--) {
                if (building->floors[i]) {
                    return; // Stop if there's a request below
                }
            }
        } else {
            building->elevator.movingUp = true; // Change direction at the bottom
        }
    }
}

int main() {
    Building building;
    initializeBuilding(&building);
    
    int choice;
    while (1) {
        printBuildingState(&building);
        printf("Enter the floor to request (0 to %d) or -1 to exit: ", MAX_FLOORS - 1);
        scanf("%d", &choice);
        
        if (choice == -1) {
            break;
        }
        
        requestFloor(&building, choice);
        
        // Simulate elevator movement
        while (true) {
            moveElevator(&building);
            if (!building.floors[building.elevator.currentFloor]) {
                if (!building.elevator.movingUp && building.elevator.currentFloor == 0) {
                    break; // Stop if at the bottom
                }
                if (building.elevator.movingUp && building.elevator.currentFloor == MAX_FLOORS - 1) {
                    break; // Stop if at the top
                }
                usleep(100000); // Sleep for a brief moment to simulate movement
            } else {
                break; // Break if we've reached a requested floor
            }
        }
    }
    
    printf("Exiting the elevator simulation. Have a nice day!\n");
    return 0;
}