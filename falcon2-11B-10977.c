//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

struct passenger {
    int floor;
    char name[50];
};

int main(void) {
    struct passenger passenger1 = {4, "John"};
    struct passenger passenger2 = {5, "Jane"};
    struct passenger passenger3 = {6, "Alice"};

    int floors[3] = {1, 2, 3};
    int elevator_floor = 1;

    srand(time(NULL));

    printf("Welcome to the Elevator Simulation!\n");

    while (elevator_floor!= 3) {
        if (elevator_floor == passenger1.floor) {
            printf("%s is waiting on floor %d.\n", passenger1.name, passenger1.floor);
        }
        else if (elevator_floor == passenger2.floor) {
            printf("%s is waiting on floor %d.\n", passenger2.name, passenger2.floor);
        }
        else if (elevator_floor == passenger3.floor) {
            printf("%s is waiting on floor %d.\n", passenger3.name, passenger3.floor);
        }

        if (elevator_floor == 1) {
            elevator_floor++;
            printf("Elevator is moving to floor %d.\n", elevator_floor);
        }
        else if (elevator_floor == 2) {
            elevator_floor++;
            printf("Elevator is moving to floor %d.\n", elevator_floor);
        }
        else if (elevator_floor == 3) {
            elevator_floor++;
            printf("Elevator is moving to floor %d.\n", elevator_floor);
        }
    }

    printf("Elevator has reached its destination.\n");

    return 0;
}