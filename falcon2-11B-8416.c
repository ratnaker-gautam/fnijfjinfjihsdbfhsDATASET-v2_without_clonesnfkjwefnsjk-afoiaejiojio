//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: sophisticated
#include <stdio.h>
#include <stdbool.h>

#define MAX_MOVEMENTS 100

typedef struct {
    int direction;
    int speed;
} Movement;

typedef struct {
    Movement movements[MAX_MOVEMENTS];
    int num_movements;
} Robot;

Robot createRobot() {
    Robot robot;
    robot.num_movements = 0;
    return robot;
}

void addMovement(Robot* robot, int direction, int speed) {
    if (robot->num_movements >= MAX_MOVEMENTS) {
        printf("Too many movements! Cannot add more.\n");
        return;
    }

    robot->movements[robot->num_movements].direction = direction;
    robot->movements[robot->num_movements].speed = speed;
    robot->num_movements++;
}

void executeMovements(Robot* robot) {
    for (int i = 0; i < robot->num_movements; i++) {
        if (robot->movements[i].direction == 1) {
            printf("Moving forward at %d speed.\n", robot->movements[i].speed);
        } else if (robot->movements[i].direction == -1) {
            printf("Moving backward at %d speed.\n", robot->movements[i].speed);
        } else if (robot->movements[i].direction == 0) {
            printf("Not moving.\n");
        }
    }
}

int main() {
    Robot robot = createRobot();

    addMovement(&robot, 1, 5);
    addMovement(&robot, -1, 2);
    addMovement(&robot, 0, 0);

    executeMovements(&robot);

    return 0;
}