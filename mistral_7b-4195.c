//MISTRAL-7B DATASET v1.0 Category: Elevator Simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>

#define NUM_FLOORS 20
#define CAPACITY 10

typedef struct {
    int floor;
    int passengers[CAPACITY];
    int num_passengers;
} Elevator;

Elevator elevator;
int current_floor = 0;

void move_elevator(int direction, int floor) {
    if (direction == 1) { // up
        if (floor > current_floor) {
            int i;
            for (i = current_floor; i < floor; i++) {
                printf("Elevator stops at floor %d\n", i);
                if (elevator.num_passengers < CAPACITY) {
                    printf("Doors open, floor %d\n", i);
                    elevator.floor = i;
                    elevator.num_passengers++;
                    printf("%d passenger boards\n", 1 + rand() % 4);
                }
            }
            current_floor = floor;
            printf("Elevator arrives at floor %d\n", floor);
            printf("Doors open, floor %d\n", floor);
        }
    } else { // down
        if (floor < current_floor) {
            int i;
            for (i = current_floor; i > floor; i--) {
                printf("Elevator stops at floor %d\n", i);
                if (elevator.num_passengers > 0) {
                    printf("Doors open, floor %d\n", i);
                    elevator.floor = i;
                    elevator.num_passengers--;
                    printf("%d passenger gets off\n", 1 + rand() % 4);
                }
            }
            current_floor = floor;
            printf("Elevator arrives at floor %d\n", floor);
            printf("Doors open, floor %d\n", floor);
        }
    }
}

int main() {
    int i, floor;

    elevator.num_passengers = 0;
    for (i = 0; i < NUM_FLOORS; i++) {
        printf("Press %d to call elevator\n", i + 1);
    }

    while (1) {
        scanf("%d", &floor);
        move_elevator(floor > current_floor ? 1 : -1, floor);
    }

    return 0;
}