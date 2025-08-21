//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct elevator {
    int floor;
    int direction;
    int capacity;
};

int main() {
    srand(time(NULL));

    struct elevator e;
    e.floor = 1;
    e.direction = 1;
    e.capacity = 4;

    printf("Elevator simulation program\n");
    printf("Initial floor: %d\n", e.floor);
    printf("Direction: %d\n", e.direction);
    printf("Capacity: %d\n", e.capacity);

    while (e.floor!= 10) {
        int request = rand() % 100;

        if (request > 50) {
            if (e.capacity > 0) {
                e.floor++;
                e.capacity--;
                printf("Floor %d: Request to go up by 1 floor. ", e.floor);
                printf("Capacity remaining: %d\n", e.capacity);
            } else {
                e.floor--;
                e.capacity--;
                printf("Floor %d: Request to go down by 1 floor. ", e.floor);
                printf("Capacity remaining: %d\n", e.capacity);
            }
        } else {
            if (e.capacity > 0) {
                e.floor++;
                e.capacity--;
                printf("Floor %d: Request to go up by 1 floor. ", e.floor);
                printf("Capacity remaining: %d\n", e.capacity);
            } else {
                e.floor--;
                e.capacity--;
                printf("Floor %d: Request to go down by 1 floor. ", e.floor);
                printf("Capacity remaining: %d\n", e.capacity);
            }
        }
    }
    printf("Elevator simulation complete\n");

    return 0;
}