//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

struct elevator {
    int floor;
    int destination;
    int status;
};

int main(int argc, char **argv) {
    struct elevator elevator;
    elevator.floor = 0;
    elevator.destination = 0;
    elevator.status = 1;

    int floors[7] = {1, 2, 3, 4, 5, 6, 7};
    int destinations[7] = {0, 0, 0, 0, 0, 0, 0};
    int open_doors[7] = {0, 0, 0, 0, 0, 0, 0};
    int open_buttons[7] = {0, 0, 0, 0, 0, 0, 0};
    int closed_doors[7] = {0, 0, 0, 0, 0, 0, 0};
    int closed_buttons[7] = {0, 0, 0, 0, 0, 0, 0};

    srand(time(NULL));

    while (elevator.floor < 7) {
        int i = 0;
        int random_number = rand() % 7;

        while (i < 7) {
            if (open_doors[random_number] == 0) {
                open_doors[random_number] = 1;
                break;
            }
            i++;
        }

        if (elevator.floor == 0) {
            elevator.destination = 0;
        } else if (elevator.floor == 1) {
            elevator.destination = 1;
        } else if (elevator.floor == 2) {
            elevator.destination = 2;
        } else if (elevator.floor == 3) {
            elevator.destination = 3;
        } else if (elevator.floor == 4) {
            elevator.destination = 4;
        } else if (elevator.floor == 5) {
            elevator.destination = 5;
        } else if (elevator.floor == 6) {
            elevator.destination = 6;
        } else {
            elevator.destination = 7;
        }

        if (elevator.status == 1) {
            elevator.status = 2;
        } else if (elevator.status == 2) {
            elevator.status = 3;
        } else if (elevator.status == 3) {
            elevator.status = 4;
        } else if (elevator.status == 4) {
            elevator.status = 5;
        } else if (elevator.status == 5) {
            elevator.status = 6;
        } else if (elevator.status == 6) {
            elevator.status = 7;
        } else {
            elevator.status = 1;
        }

        printf("Elevator at floor %d with destination %d and status %d.\n", elevator.floor, elevator.destination, elevator.status);
        printf("Press 1 to open the door at floor %d, 2 to open the button at floor %d, 3 to close the door at floor %d, 4 to close the button at floor %d.\n", elevator.floor, elevator.destination, elevator.floor, elevator.destination);
        printf("Press 5 to move up to floor %d, 6 to move up to floor %d, 7 to move up to floor %d, 8 to move up to floor %d.\n", elevator.floor + 1, elevator.floor + 2, elevator.floor + 3, elevator.floor + 4);
        printf("Press 9 to move down to floor %d, 10 to move down to floor %d, 11 to move down to floor %d, 12 to move down to floor %d.\n", elevator.floor - 1, elevator.floor - 2, elevator.floor - 3, elevator.floor - 4);
        printf("Press 0 to exit the elevator.\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (elevator.status == 1 || elevator.status == 2) {
                    open_doors[elevator.floor] = 0;
                    printf("Door at floor %d closed.\n", elevator.floor);
                } else {
                    printf("Door at floor %d is already closed.\n", elevator.floor);
                }
                break;
            case 2:
                if (elevator.status == 1 || elevator.status == 2) {
                    open_buttons[elevator.destination] = 0;
                    printf("Button at floor %d closed.\n", elevator.destination);
                } else {
                    printf("Button at floor %d is already closed.\n", elevator.destination);
                }
                break;
            case 3:
                if (elevator.status == 3 || elevator.status == 4 || elevator.status == 5 || elevator.status == 6 || elevator.status == 7) {
                    closed_doors[elevator.floor] = 1;
                    printf("Door at floor %d opened.\n", elevator.floor);
                } else {
                    printf("Door at floor %d is already open.\n", elevator.floor);
                }
                break;
            case 4:
                if (elevator.status == 3 || elevator.status == 4 || elevator.status == 5 || elevator.status == 6 || elevator.status == 7) {
                    closed_buttons[elevator.destination] = 1;
                    printf("Button at floor %d opened.\n", elevator.destination);
                } else {
                    printf("Button at floor %d is already open.\n", elevator.destination);
                }
                break;
            case 5:
                if (elevator.floor < 7) {
                    elevator.floor++;
                    elevator.status = 1;
                } else {
                    printf("Elevator cannot move up any further.\n");
                }
                break;
            case 6:
                if (elevator.floor < 7) {
                    elevator.floor++;
                    elevator.status = 2;
                } else {
                    printf("Elevator cannot move up any further.\n");
                }
                break;
            case 7:
                if (elevator.floor < 7) {
                    elevator.floor++;
                    elevator.status = 3;
                } else {
                    printf("Elevator cannot move up any further.\n");
                }
                break;
            case 8:
                if (elevator.floor < 7) {
                    elevator.floor++;
                    elevator.status = 4;
                } else {
                    printf("Elevator cannot move up any further.\n");
                }
                break;
            case 9:
                if (elevator.floor > 0) {
                    elevator.floor--;
                    elevator.status = 5;
                } else {
                    printf("Elevator cannot move down any further.\n");
                }
                break;
            case 10:
                if (elevator.floor > 0) {
                    elevator.floor--;
                    elevator.status = 6;
                } else {
                    printf("Elevator cannot move down any further.\n");
                }
                break;
            case 11:
                if (elevator.floor > 0) {
                    elevator.floor--;
                    elevator.status = 7;
                } else {
                    printf("Elevator cannot move down any further.\n");
                }
                break;
            case 12:
                if (elevator.floor > 0) {
                    elevator.floor--;
                    elevator.status = 8;
                } else {
                    printf("Elevator cannot move down any further.\n");
                }
                break;
            case 0:
                return 0;
        }
    }
}