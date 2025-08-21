//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: careful
#include <stdio.h>

typedef struct elevator {
    int floor;
    int direction;
    int door_open;
} elevator;

void initialize() {
    elevator elevator = { 0, -1, 0 };
    printf("Elevator initialized\n");
}

void move(int direction) {
    elevator elevator = { 0, 0, 0 };
    if (direction == 1) {
        elevator.direction = 1;
    } else {
        elevator.direction = -1;
    }
    elevator.floor += elevator.direction;
    printf("Moving to floor %d\n", elevator.floor);
}

void open_doors() {
    elevator elevator = { 0, 0, 0 };
    if (elevator.floor == 0 || elevator.direction == -1) {
        elevator.door_open = 1;
        printf("Opening doors\n");
    } else {
        elevator.door_open = 0;
        printf("Closing doors\n");
    }
}

void close_doors() {
    elevator elevator = { 0, 0, 0 };
    if (elevator.floor == 0 || elevator.direction == 1) {
        elevator.door_open = 0;
        printf("Closing doors\n");
    } else {
        elevator.door_open = 1;
        printf("Opening doors\n");
    }
}

void exit() {
    printf("Exiting...\n");
    exit(0);
}

int main() {
    initialize();
    int direction;
    int choice;

    do {
        printf("1. Move up\n");
        printf("2. Move down\n");
        printf("3. Open doors\n");
        printf("4. Close doors\n");
        printf("5. Stop\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Moving up\n");
                move(1);
                break;
            case 2:
                printf("Moving down\n");
                move(-1);
                break;
            case 3:
                open_doors();
                break;
            case 4:
                close_doors();
                break;
            case 5:
                break;
            case 6:
                exit();
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= 5);

    return 0;
}