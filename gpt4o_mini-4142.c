//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>

#define MAX_FLOORS 10

typedef struct {
    int currentFloor;
    bool goingUp;
} Elevator;

typedef struct {
    bool requests[MAX_FLOORS];
} RequestQueue;

void initializeQueue(RequestQueue *queue) {
    for (int i = 0; i < MAX_FLOORS; i++) {
        queue->requests[i] = false;
    }
}

void displayElevatorStatus(Elevator *elevator) {
    printf("Elevator is on floor: %d, Going %s\n", elevator->currentFloor, elevator->goingUp ? "Up" : "Down");
}

void callElevator(RequestQueue *queue, int floor) {
    if (floor < 0 || floor >= MAX_FLOORS) {
        printf("Invalid floor selected!\n");
        return;
    }
    queue->requests[floor] = true;
    printf("Request received for floor: %d\n", floor);
}

void moveElevator(Elevator *elevator, RequestQueue *queue) {
    while (true) {
        bool moved = false;
        if (elevator->goingUp) {
            for (int i = elevator->currentFloor + 1; i < MAX_FLOORS; i++) {
                if (queue->requests[i]) {
                    elevator->currentFloor = i;
                    queue->requests[i] = false;
                    moved = true;
                    break;
                }
            }
            if (!moved) {
                elevator->goingUp = false; // Change direction if no more requests above
            }
        } else {
            for (int i = elevator->currentFloor - 1; i >= 0; i--) {
                if (queue->requests[i]) {
                    elevator->currentFloor = i;
                    queue->requests[i] = false;
                    moved = true;
                    break;
                }
            }
            if (!moved) {
                elevator->goingUp = true; // Change direction if no more requests below
            }
        }
        displayElevatorStatus(elevator);
        sleep(1); // Simulating the time taken to move
    }
}

int main() {
    Elevator elevator = {0, true}; // Start on floor 0, going up
    RequestQueue queue;

    initializeQueue(&queue);

    int choice;
    printf("Welcome to the Elevator Simulation!\n");
    while (true) {
        printf("Select floor to call elevator (0-%d) or -1 to exit: ", MAX_FLOORS-1);
        scanf("%d", &choice);
        if (choice == -1) {
            printf("Exiting the simulation.\n");
            break;
        }
        callElevator(&queue, choice);
    }

    // This runs the elevator logic in the main thread. In a real application, this might be in a separate thread.
    moveElevator(&elevator, &queue);

    return 0; // Program will not reach here due to infinite loop in moveElevator
}