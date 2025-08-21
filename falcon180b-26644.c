//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_PASSENGERS 20

typedef struct {
    int floor;
    int destination;
} Passenger;

void initializePassengers(Passenger passengers[]);
void printPassengers(Passenger passengers[]);
void movePassengers(Passenger passengers[], int elevatorFloor, int elevatorDirection);

int main() {
    Passenger passengers[NUM_PASSENGERS];
    int elevatorFloor = 0;
    int elevatorDirection = 1;

    srand(time(NULL));
    initializePassengers(passengers);

    while (1) {
        system("clear");
        printf("Current Floor: %d\n", elevatorFloor);
        printPassengers(passengers);

        int choice;
        printf("Enter your choice:\n1. Call elevator\n2. Get off\n3. Emergency stop\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (elevatorFloor == 0 || elevatorDirection == 1) {
                    for (int i = 0; i < NUM_FLOORS; i++) {
                        if (passengers[i].destination == elevatorFloor) {
                            movePassengers(passengers, i, 1);
                            break;
                        }
                    }
                } else if (elevatorFloor == NUM_FLOORS - 1 || elevatorDirection == -1) {
                    for (int i = NUM_FLOORS - 1; i >= 0; i--) {
                        if (passengers[i].destination == elevatorFloor) {
                            movePassengers(passengers, i, -1);
                            break;
                        }
                    }
                }
                break;
            case 2:
                for (int i = 0; i < NUM_PASSENGERS; i++) {
                    if (passengers[i].floor == elevatorFloor && passengers[i].destination == elevatorFloor) {
                        passengers[i].floor = -1;
                    }
                }
                break;
            case 3:
                elevatorFloor = 0;
                elevatorDirection = 1;
                break;
            default:
                printf("Invalid choice\n");
        }

        usleep(100000);
    }

    return 0;
}

void initializePassengers(Passenger passengers[]) {
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        passengers[i].floor = rand() % NUM_FLOORS;
        passengers[i].destination = rand() % NUM_FLOORS;
    }
}

void printPassengers(Passenger passengers[]) {
    printf("Passengers:\n");
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        if (passengers[i].floor >= 0) {
            printf("%d -> %d\n", passengers[i].floor, passengers[i].destination);
        }
    }
}

void movePassengers(Passenger passengers[], int elevatorFloor, int elevatorDirection) {
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        if (passengers[i].floor == elevatorFloor && passengers[i].destination!= elevatorFloor) {
            passengers[i].floor += elevatorDirection;
        }
    }
}