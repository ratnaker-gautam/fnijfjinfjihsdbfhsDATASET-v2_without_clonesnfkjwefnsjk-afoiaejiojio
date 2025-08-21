//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define X_SIZE 10
#define Y_SIZE 10

typedef struct {
    int x;
    int y;
    int direction; // 0 = north, 1 = east, 2 = south, 3 = west
} Robot;

Robot robot;

void move_robot(Robot *robot, int distance) {
    switch (robot->direction) {
        case 0:
            robot->y -= distance;
            break;
        case 1:
            robot->x += distance;
            break;
        case 2:
            robot->y += distance;
            break;
        case 3:
            robot->x -= distance;
            break;
    }
}

void turn_robot(Robot *robot, int direction) {
    robot->direction = (robot->direction + direction) % 4;
}

void place_robot(Robot *robot, int x, int y, int direction) {
    robot->x = x;
    robot->y = y;
    robot->direction = direction;
}

int main() {
    // Initialize the robot
    place_robot(&robot, 0, 0, 0);

    // Move the robot around randomly
    srand(time(NULL));
    for (int i = 0; i < 100; i++) {
        int distance = rand() % 10 + 1;
        int direction = rand() % 2;

        if (direction == 0) {
            move_robot(&robot, distance);
        } else {
            turn_robot(&robot, direction);
        }

        // Print the robot's position
        printf("Robot position: (%d, %d)\n", robot.x, robot.y);
    }

    return 0;
}