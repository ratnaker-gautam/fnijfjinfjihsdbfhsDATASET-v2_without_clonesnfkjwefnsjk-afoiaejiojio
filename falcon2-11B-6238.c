//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

typedef struct elevator {
    int floors;
    int currentFloor;
    int direction;
    int passengers;
} elevator;

int main() {
    elevator e1 = {5, 0, 0, 0};
    elevator e2 = {5, 2, 0, 0};
    elevator e3 = {5, 4, 0, 0};
    elevator e4 = {5, 0, 0, 0};
    elevator e5 = {5, 3, 0, 0};

    int i;
    int direction = 0;
    int time = 0;

    while (time < 10) {
        for (i = 0; i < 5; i++) {
            if (e1.passengers > 0) {
                e1.currentFloor = e1.currentFloor + direction;
                if (e1.currentFloor > e1.floors) {
                    e1.currentFloor = e1.floors;
                }
                e1.direction = 1;
            } else {
                e1.currentFloor = e1.currentFloor + direction;
                if (e1.currentFloor < 0) {
                    e1.currentFloor = 0;
                }
                e1.direction = -1;
            }
            if (e2.passengers > 0) {
                e2.currentFloor = e2.currentFloor + direction;
                if (e2.currentFloor > e2.floors) {
                    e2.currentFloor = e2.floors;
                }
                e2.direction = 1;
            } else {
                e2.currentFloor = e2.currentFloor + direction;
                if (e2.currentFloor < 0) {
                    e2.currentFloor = 0;
                }
                e2.direction = -1;
            }
            if (e3.passengers > 0) {
                e3.currentFloor = e3.currentFloor + direction;
                if (e3.currentFloor > e3.floors) {
                    e3.currentFloor = e3.floors;
                }
                e3.direction = 1;
            } else {
                e3.currentFloor = e3.currentFloor + direction;
                if (e3.currentFloor < 0) {
                    e3.currentFloor = 0;
                }
                e3.direction = -1;
            }
            if (e4.passengers > 0) {
                e4.currentFloor = e4.currentFloor + direction;
                if (e4.currentFloor > e4.floors) {
                    e4.currentFloor = e4.floors;
                }
                e4.direction = 1;
            } else {
                e4.currentFloor = e4.currentFloor + direction;
                if (e4.currentFloor < 0) {
                    e4.currentFloor = 0;
                }
                e4.direction = -1;
            }
            if (e5.passengers > 0) {
                e5.currentFloor = e5.currentFloor + direction;
                if (e5.currentFloor > e5.floors) {
                    e5.currentFloor = e5.floors;
                }
                e5.direction = 1;
            } else {
                e5.currentFloor = e5.currentFloor + direction;
                if (e5.currentFloor < 0) {
                    e5.currentFloor = 0;
                }
                e5.direction = -1;
            }
            if (e1.currentFloor == e2.currentFloor) {
                e1.passengers++;
                e2.passengers--;
                printf("E1 and E2 meet at floor %d\n", e1.currentFloor);
            } else if (e2.currentFloor == e3.currentFloor) {
                e2.passengers++;
                e3.passengers--;
                printf("E2 and E3 meet at floor %d\n", e2.currentFloor);
            } else if (e3.currentFloor == e4.currentFloor) {
                e3.passengers++;
                e4.passengers--;
                printf("E3 and E4 meet at floor %d\n", e3.currentFloor);
            } else if (e4.currentFloor == e5.currentFloor) {
                e4.passengers++;
                e5.passengers--;
                printf("E4 and E5 meet at floor %d\n", e4.currentFloor);
            }
            time++;
        }
        printf("Time: %d\n", time);
    }
    printf("Simulation ends.\n");
    return 0;
}