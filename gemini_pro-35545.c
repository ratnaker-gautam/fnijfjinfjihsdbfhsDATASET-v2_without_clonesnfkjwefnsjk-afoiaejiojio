//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROBOT_NAME "R2-D2"

typedef enum {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    STOP
} Direction;

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char *name;
    Position position;
    Direction direction;
} Robot;

void move_robot(Robot *robot, Direction direction) {
    switch (direction) {
        case FORWARD:
            robot->position.y++;
            break;
        case BACKWARD:
            robot->position.y--;
            break;
        case LEFT:
            robot->position.x--;
            break;
        case RIGHT:
            robot->position.x++;
            break;
        case STOP:
            break;
    }
}

void print_robot_status(Robot *robot) {
    printf("%s is at position (%d, %d) and is facing %s.\n",
           robot->name, robot->position.x, robot->position.y,
           robot->direction == FORWARD ? "forward" :
           robot->direction == BACKWARD ? "backward" :
           robot->direction == LEFT ? "left" :
           robot->direction == RIGHT ? "right" : "stopped");
}

int main() {
    Robot robot;
    robot.name = ROBOT_NAME;
    robot.position.x = 0;
    robot.position.y = 0;
    robot.direction = FORWARD;

    // Move the robot around
    move_robot(&robot, FORWARD);
    move_robot(&robot, RIGHT);
    move_robot(&robot, FORWARD);
    move_robot(&robot, LEFT);
    move_robot(&robot, BACKWARD);

    // Print the robot's status
    print_robot_status(&robot);

    return 0;
}