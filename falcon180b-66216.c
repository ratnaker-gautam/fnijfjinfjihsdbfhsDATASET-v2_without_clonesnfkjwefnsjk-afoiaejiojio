//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOORS 20

typedef struct {
    int floor;
    int direction;
    int targetFloor;
} Elevator;

Elevator elevators[3];
int numElevators;

void initializeElevators() {
    for (int i = 0; i < 3; i++) {
        elevators[i].floor = 1;
        elevators[i].direction = 0;
        elevators[i].targetFloor = 0;
    }
    numElevators = 0;
}

void requestElevator(int floor, int direction) {
    for (int i = 0; i < 3; i++) {
        if (elevators[i].floor == floor && elevators[i].direction == 0) {
            elevators[i].targetFloor = floor;
            elevators[i].direction = direction;
            elevators[i].floor = floor;
            numElevators++;
            break;
        }
    }
}

void moveElevators() {
    for (int i = 0; i < numElevators; i++) {
        int elevator = (i + 2) % 3;
        if (elevators[elevator].direction == 1) {
            elevators[elevator].floor++;
        } else {
            elevators[elevator].floor--;
        }
        if (elevators[elevator].floor == elevators[elevator].targetFloor) {
            elevators[elevator].direction = 0;
            elevators[elevator].targetFloor = 0;
            numElevators--;
        }
    }
}

int main() {
    initializeElevators();
    int choice;
    while (1) {
        printf("Elevator Control System\n");
        printf("1. Request elevator\n");
        printf("2. Move elevators\n");
        printf("3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                int floor, direction;
                printf("Enter floor number: ");
                scanf("%d", &floor);
                printf("Enter direction (1=up, 0=down): ");
                scanf("%d", &direction);
                requestElevator(floor, direction);
                break;
            case 2:
                moveElevators();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}