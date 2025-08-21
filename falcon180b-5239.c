//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

#define NUM_FLOORS 10
#define NUM_PASSENGERS 20

// Struct to represent a passenger
typedef struct {
    int floor;
    int destination;
} Passenger;

// Struct to represent an elevator
typedef struct {
    int currentFloor;
    int currentDirection;
    int numPassengers;
    Passenger passengers[NUM_PASSENGERS];
} Elevator;

// Function to initialize an elevator
void initElevator(Elevator* elevator) {
    elevator->currentFloor = 0;
    elevator->currentDirection = 1;
    elevator->numPassengers = 0;
}

// Function to add a passenger to an elevator
void addPassenger(Elevator* elevator, int floor, int destination) {
    if (elevator->numPassengers == NUM_PASSENGERS) {
        printf("Sorry, the elevator is full.\n");
        return;
    }

    elevator->passengers[elevator->numPassengers].floor = floor;
    elevator->passengers[elevator->numPassengers].destination = destination;
    elevator->numPassengers++;

    printf("Passenger added: Floor %d -> Destination %d\n", floor, destination);
}

// Function to remove a passenger from an elevator
void removePassenger(Elevator* elevator, int floor) {
    int i;
    for (i = 0; i < elevator->numPassengers; i++) {
        if (elevator->passengers[i].floor == floor) {
            if (elevator->passengers[i].destination == floor) {
                printf("Passenger removed: Floor %d -> Destination %d\n", floor, floor);
            } else {
                printf("Passenger removed: Floor %d -> Destination %d\n", floor, elevator->passengers[i].destination);
            }
            elevator->numPassengers--;
            break;
        }
    }
}

// Function to move an elevator up or down
void moveElevator(Elevator* elevator, int direction) {
    int i;
    for (i = 0; i < elevator->numPassengers; i++) {
        if (elevator->passengers[i].destination == elevator->currentFloor) {
            if (direction == 1 && elevator->currentFloor < NUM_FLOORS - 1) {
                elevator->currentFloor++;
            } else if (direction == -1 && elevator->currentFloor > 0) {
                elevator->currentFloor--;
            }

            printf("Elevator moving: Floor %d -> Floor %d\n", elevator->currentFloor, elevator->currentFloor + direction);
            break;
        }
    }
}

int main() {
    Elevator elevator;
    initElevator(&elevator);

    int choice;
    while (1) {
        printf("1. Add passenger\n2. Remove passenger\n3. Move elevator\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Add passenger
                int floor, destination;
                printf("Enter floor: ");
                scanf("%d", &floor);
                printf("Enter destination: ");
                scanf("%d", &destination);
                addPassenger(&elevator, floor, destination);
                break;

            case 2:
                // Remove passenger
                int rFloor;
                printf("Enter floor: ");
                scanf("%d", &rFloor);
                removePassenger(&elevator, rFloor);
                break;

            case 3:
                // Move elevator
                int d;
                printf("Enter direction (1 for up, -1 for down): ");
                scanf("%d", &d);
                moveElevator(&elevator, d);
                break;

            case 4:
                // Exit
                return 0;

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}