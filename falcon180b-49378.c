//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 100
#define MIN_SPEED 0
#define ACCELERATION 10
#define DECELERATION 10
#define TURN_RATE 10

typedef struct {
    int x, y;
} Point;

void move_vehicle(int direction, int speed, Point *position) {
    if (direction == 1) {
        position->x += speed;
    } else {
        position->x -= speed;
    }
}

void turn_vehicle(int direction, int speed, Point *position) {
    if (direction == 1) {
        position->y += speed;
    } else {
        position->y -= speed;
    }
}

int main() {
    srand(time(NULL));
    Point position = {0, 0};
    int speed = MIN_SPEED;
    int direction = 0;

    while (1) {
        system("clear");
        printf("Speed: %d\n", speed);
        printf("Direction: %d\n", direction);

        int choice = rand() % 4;
        if (choice == 0) {
            speed += ACCELERATION;
        } else if (choice == 1) {
            speed -= DECELERATION;
        } else if (choice == 2) {
            direction = rand() % 2;
        }

        move_vehicle(direction, speed, &position);
        turn_vehicle(direction, speed, &position);

        printf("Position: (%d, %d)\n", position.x, position.y);
        usleep(100000);
    }

    return 0;
}