//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int floor;
    int direction;
    int count;
} elevator;

int main() {
    elevator up, down;
    up.floor = 1;
    up.direction = 1;
    up.count = 0;
    down.floor = 5;
    down.direction = -1;
    down.count = 0;

    while (1) {
        printf("Up: %d\n", up.floor);
        printf("Down: %d\n", down.floor);

        if (up.floor == down.floor) {
            if (up.direction == 1) {
                up.floor++;
            } else if (up.direction == -1) {
                up.floor--;
            }
            up.count++;
        } else if (up.floor > down.floor) {
            if (up.direction == 1) {
                up.floor++;
            } else if (up.direction == -1) {
                up.floor--;
            }
            up.count++;
        } else {
            if (down.direction == 1) {
                down.floor++;
            } else if (down.direction == -1) {
                down.floor--;
            }
            down.count++;
        }

        if (up.count == 10 || down.count == 10) {
            printf("Elevator up reached floor %d\n", up.floor);
            printf("Elevator down reached floor %d\n", down.floor);
            break;
        }
    }

    return 0;
}