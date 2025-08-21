//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_FLOORS 10
#define MAX_CAPACITY 5

typedef struct {
    int currentFloor;
    int targetFloor;
    int numPassengers;
} Elevator;

typedef struct {
    int id;
    int destinationFloor;
} Passenger;

void initializeElevator(Elevator *elevator) {
    elevator->currentFloor = 0;
    elevator->targetFloor = -1; // No target
    elevator->numPassengers = 0;
}

void displayElevatorStatus(Elevator *elevator) {
    printf("🚪 Elevator is currently at floor %d.\n", elevator->currentFloor);
    if (elevator->targetFloor >= 0) {
        printf("🚀 Moving to floor %d.\n", elevator->targetFloor);
    } else {
        printf("🚧 Standby mode.\n");
    }
}

void callElevator(Elevator *elevator, int requestedFloor) {
    if (elevator->targetFloor == -1) {
        elevator->targetFloor = requestedFloor;
        printf("📞 Elevated called to floor %d!\n", requestedFloor);
    } else {
        printf("📞 Elevator is busy. Please wait...\n");
    }
}

int pickRandomFloor() {
    return rand() % MAX_FLOORS;
}

void loadPassengers(Elevator *elevator, Passenger *passengers) {
    if (elevator->numPassengers < MAX_CAPACITY) {
        for (int i = elevator->numPassengers; i < MAX_CAPACITY; i++) {
            passengers[i].id = i + 1;
            passengers[i].destinationFloor = pickRandomFloor();
            printf("👤 Passenger %d entered, going to floor %d!\n", passengers[i].id, passengers[i].destinationFloor);
            elevator->numPassengers++;
            if (elevator->numPassengers >= MAX_CAPACITY) break;
        }
    } else {
        printf("🚫 Elevator is full! No more passengers can enter.\n");
    }
}

void moveElevator(Elevator *elevator) {
    if (elevator->targetFloor != -1) {
        if (elevator->currentFloor < elevator->targetFloor) {
            elevator->currentFloor++;
        } else if (elevator->currentFloor > elevator->targetFloor) {
            elevator->currentFloor--;
        }

        printf("🛗 Elevating... Now at floor %d.\n", elevator->currentFloor);
        if (elevator->currentFloor == elevator->targetFloor) {
            printf("🎉 Arrived at floor %d!\n", elevator->targetFloor);
            elevator->targetFloor = -1; // Reset target
        }
    }
}

void unloadPassengers(Elevator *elevator, Passenger *passengers) {
    for (int i = 0; i < elevator->numPassengers; i++) {
        if (passengers[i].destinationFloor == elevator->currentFloor) {
            printf("👋 Passenger %d exited at floor %d!\n", passengers[i].id, elevator->currentFloor);
            passengers[i].id = 0; // Mark as exited (or could remove)
            elevator->numPassengers--;
        }
    }
}

int main() {
    Elevator elevator;
    Passenger passengers[MAX_CAPACITY];
    
    srand(time(NULL));
    initializeElevator(&elevator);
    
    printf("🚀 Welcome to the C Elevator Simulation! 🚀\n");

    while (1) {
        displayElevatorStatus(&elevator);
        
        // Randomly call the elevator to a floor
        if (rand() % 3 == 0) { // Randomly decide if we need to call an elevator
            int requestedFloor = rand() % MAX_FLOORS;
            callElevator(&elevator, requestedFloor);
        }

        // Load passengers into the elevator
        loadPassengers(&elevator, passengers);
        
        // Move elevator
        moveElevator(&elevator);
        
        // Check for unloading passengers
        unloadPassengers(&elevator, passengers);

        sleep(1); // Simulate the elevator operation time
    }
    
    return 0;
}