//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef enum {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    STOP
} Direction;

struct Robot {
    int x;
    int y;
    Direction direction;
};

void move_robot(struct Robot *robot, Direction direction) {
    switch (direction) {
        case FORWARD:
            robot->y++;
            break;
        case BACKWARD:
            robot->y--;
            break;
        case LEFT:
            robot->x--;
            break;
        case RIGHT:
            robot->x++;
            break;
        case STOP:
            break;
    }
}

int main() {
    srand(time(NULL));

    struct Robot robot = {0, 0, FORWARD};

    for (int i = 0; i < 100; i++) {
        // Get a random direction.
        Direction direction = rand() % 5;

        // Move the robot in that direction.
        move_robot(&robot, direction);

        // Print the robot's position.
        printf("Robot position: (%d, %d)\n", robot.x, robot.y);
    }

    return 0;
}