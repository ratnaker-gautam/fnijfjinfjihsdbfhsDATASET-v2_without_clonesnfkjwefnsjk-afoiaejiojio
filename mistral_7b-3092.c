//MISTRAL-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FORWARD 0
#define BACKWARD 1
#define LEFT 2
#define RIGHT 3
#define STOP 4

void moveVehicle(int *x, int *y, int direction, int speed) {
    switch (direction) {
        case FORWARD:
            *y += speed;
            break;
        case BACKWARD:
            *y -= speed;
            break;
        case LEFT:
            *x -= speed;
            break;
        case RIGHT:
            *x += speed;
            break;
        case STOP:
            break;
    }
}

int main() {
    srand(time(NULL));
    int x = 0, y = 0;
    int direction = STOP;
    int speed = 2;

    printf("Remote Controlled Vehicle Simulation\n");
    printf("x: %d, y: %d\n", x, y);

    while (1) {
        int remoteInput = rand() % 5;
        switch (remoteInput) {
            case 0:
                direction = FORWARD;
                break;
            case 1:
                direction = BACKWARD;
                break;
            case 2:
                direction = LEFT;
                break;
            case 3:
                direction = RIGHT;
                break;
            case 4:
                direction = STOP;
                break;
        }

        moveVehicle(&x, &y, direction, speed);
        printf("x: %d, y: %d\n", x, y);

        if (x < -10 || x > 10 || y < -10 || y > 10) {
            printf("Vehicle has left the arena. Game Over.\n");
            break;
        }

        pause(); // Simulate delay between remote control actions
    }

    return 0;
}