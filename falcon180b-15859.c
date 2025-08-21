//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 100
#define MIN_SPEED 50
#define TURN_RADIUS 10
#define FORWARD_SPEED 70
#define BACKWARD_SPEED 30
#define LEFT_SPEED 100
#define RIGHT_SPEED 100
#define STOP_SPEED 0

typedef struct {
    int x;
    int y;
} Point;

void move(int dx, int dy) {
    printf("Moving %d,%d\n", dx, dy);
}

void turn(int angle) {
    printf("Turning %d degrees\n", angle);
}

void rc_vehicle() {
    int x = 0, y = 0;
    int speed = FORWARD_SPEED;
    int turn_speed = TURN_RADIUS;

    srand(time(NULL));

    while (1) {
        move(speed, 0);
        turn(turn_speed);
        speed = (rand() % (MAX_SPEED - MIN_SPEED + 1)) + MIN_SPEED;
        turn_speed = (rand() % (TURN_RADIUS * 2 + 1)) - TURN_RADIUS;

        if (speed == STOP_SPEED) {
            printf("Stopped\n");
            break;
        }
    }
}

int main() {
    rc_vehicle();
    return 0;
}