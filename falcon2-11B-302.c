//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_MOVE_DISTANCE 1000
#define MAX_MOVE_TIME 10

int main() {
    int move_direction = 0; // 0 = forward, 1 = left, 2 = right
    int move_distance = 0;
    int move_time = 0;

    while (1) {
        printf("Enter direction (0 = forward, 1 = left, 2 = right): ");
        scanf("%d", &move_direction);

        printf("Enter distance: ");
        scanf("%d", &move_distance);

        printf("Enter time (in seconds): ");
        scanf("%d", &move_time);

        if (move_direction == 0) {
            moveForward(move_distance);
            moveRobot(move_time);
        } else if (move_direction == 1) {
            moveLeft(move_distance);
            moveRobot(move_time);
        } else if (move_direction == 2) {
            moveRight(move_distance);
            moveRobot(move_time);
        } else {
            printf("Invalid direction\n");
        }
    }

    return 0;
}

void moveForward(int distance) {
    int i;
    for (i = 0; i < distance; i++) {
        printf("Moving forward...\n");
        sleep(1);
    }
    printf("Robot is now moving forward\n");
}

void moveLeft(int distance) {
    int i;
    for (i = 0; i < distance; i++) {
        printf("Moving left...\n");
        sleep(1);
    }
    printf("Robot is now moving left\n");
}

void moveRight(int distance) {
    int i;
    for (i = 0; i < distance; i++) {
        printf("Moving right...\n");
        sleep(1);
    }
    printf("Robot is now moving right\n");
}

void moveRobot(int time) {
    sleep(time);
    printf("Robot is now moving\n");
}