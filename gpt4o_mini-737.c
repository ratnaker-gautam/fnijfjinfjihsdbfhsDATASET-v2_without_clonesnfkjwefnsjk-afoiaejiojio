//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 5

typedef struct {
    int currentFloor;
    int destinationFloor;
} Passenger;

typedef struct {
    int currentFloor;
    Passenger passengers[MAX_PASSENGERS];
    int passengerCount;
} Elevator;

void initElevator(Elevator* elevator) {
    elevator->currentFloor = 0; // Start at the ground floor
    elevator->passengerCount = 0;
    printf("Elevator initialized! Ready to go! 🚀\n");
}

void addPassenger(Elevator* elevator, int destinationFloor) {
    if (elevator->passengerCount < MAX_PASSENGERS) {
        elevator->passengers[elevator->passengerCount].currentFloor = elevator->currentFloor;
        elevator->passengers[elevator->passengerCount].destinationFloor = destinationFloor;
        elevator->passengerCount++;
        printf("New passenger added! Going to floor %d! 🎉\n", destinationFloor);
    } else {
        printf("Elevator full! Can't take more passengers! 😱\n");
    }
}

void moveElevator(Elevator* elevator, int targetFloor) {
    printf("🚪 Closing doors... Let's hit the button for floor %d!\n", targetFloor);
    while (elevator->currentFloor != targetFloor) {
        if (targetFloor > elevator->currentFloor) {
            elevator->currentFloor++;
            printf("Going up! Current floor: %d\n", elevator->currentFloor);
        } else {
            elevator->currentFloor--;
            printf("Going down! Current floor: %d\n", elevator->currentFloor);
        }
        sleep(1); // Simulating travel time
    }
    printf("Arrived at floor %d! 🥳\n", elevator->currentFloor);
    unloadPassengers(elevator);
}

void unloadPassengers(Elevator* elevator) {
    for (int i = 0; i < elevator->passengerCount; i++) {
        if (elevator->passengers[i].destinationFloor == elevator->currentFloor) {
            printf("🚪 Opening doors! Passenger leaving for floor %d!\n", elevator->passengers[i].destinationFloor);
            elevator->passengerCount--;
            // Shift remaining passengers
            for (int j = i; j < elevator->passengerCount; j++) {
                elevator->passengers[j] = elevator->passengers[j + 1];
            }
            i--; // Decrement to check the next passenger after shifting
        }
    }
}

void printMenu() {
    printf("\n=== Welcome to the Elevator Control System! ===\n");
    printf("1. Add Passenger\n");
    printf("2. Move Elevator\n");
    printf("3. Exit\n");
    printf("===============================================\n");
}

int main() {
    Elevator elevator;
    initElevator(&elevator);

    int choice, destinationFloor;

    while (1) {
        printMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter destination floor (0 to %d): ", MAX_FLOORS - 1);
                scanf("%d", &destinationFloor);
                if (destinationFloor < 0 || destinationFloor >= MAX_FLOORS) {
                    printf("Invalid floor! Please choose a floor between 0 and %d.\n", MAX_FLOORS - 1);
                } else {
                    addPassenger(&elevator, destinationFloor);
                }
                break;
            case 2:
                if (elevator.passengerCount > 0) {
                    destinationFloor = elevator.passengers[0].destinationFloor; // Move to the first passenger's floor
                    moveElevator(&elevator, destinationFloor);
                } else {
                    printf("No passengers to move! 🥱\n");
                }
                break;
            case 3:
                printf("Exiting Elevator Control System. Have a great day! 🌞\n");
                exit(0);
            default:
                printf("Invalid option! Please select 1, 2, or 3.\n");
        }
    }

    return 0;
}