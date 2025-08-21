//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FORWARD 1
#define BACKWARD 2
#define LEFT 3
#define RIGHT 4
#define STOP 0

typedef struct {
    int x;
    int y;
    int direction;
} RC_Car;

RC_Car car = {0, 0, FORWARD};

void move_car(int direction) {
    switch (direction) {
        case FORWARD:
            car.y++;
            break;
        case BACKWARD:
            car.y--;
            break;
        case LEFT:
            car.x--;
            break;
        case RIGHT:
            car.x++;
            break;
        default:
            break;
    }
}

void turn_car(int direction) {
    car.direction = direction;
}

void display_car() {
    printf("(%d, %d)\n", car.x, car.y);
}

int main() {
    srand(time(NULL));

    while (1) {
        int direction = rand() % 5;

        if (direction != STOP) {
            move_car(direction);
        }

        display_car();
    }

    return 0;
}