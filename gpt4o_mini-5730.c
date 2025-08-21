//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define MAX_X 10
#define MAX_Y 10

typedef struct {
    int x;
    int y;
} Position;

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    STOP
} Direction;

void printGrid(Position *robot) {
    for (int y = MAX_Y - 1; y >= 0; y--) {
        for (int x = 0; x < MAX_X; x++) {
            if (robot->x == x && robot->y == y) {
                printf("[R] ");
            } else {
                printf("[ ] ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

void moveRobot(Position *robot, Direction dir) {
    switch (dir) {
    case UP:
        if (robot->y + 1 < MAX_Y) {
            robot->y++;
        }
        break;
    case DOWN:
        if (robot->y - 1 >= 0) {
            robot->y--;
        }
        break;
    case LEFT:
        if (robot->x - 1 >= 0) {
            robot->x--;
        }
        break;
    case RIGHT:
        if (robot->x + 1 < MAX_X) {
            robot->x++;
        }
        break;
    case STOP:
        break;
    }
}

Direction getDirection(char input) {
    switch (input) {
    case 'w': return UP;
    case 's': return DOWN;
    case 'a': return LEFT;
    case 'd': return RIGHT;
    case 'q': return STOP;
    default: return STOP;
    }
}

double calculateDistance(Position *robot, Position *target) {
    return sqrt(pow(target->x - robot->x, 2) + pow(target->y - robot->y, 2));
}

void moveTowardsTarget(Position *robot, Position *target) {
    if (calculateDistance(robot, target) < 1.0) {
        return; // Target reached
    }
    
    if (target->y > robot->y) {
        moveRobot(robot, UP);
    } else if (target->y < robot->y) {
        moveRobot(robot, DOWN);
    }
    
    if (target->x > robot->x) {
        moveRobot(robot, RIGHT);
    } else if (target->x < robot->x) {
        moveRobot(robot, LEFT);
    }
}

int main() {
    Position robot = {0, 0};
    Position target = {MAX_X - 1, MAX_Y - 1};

    char input;
    printf("Robot Simulation. Move the robot using 'w', 'a', 's', 'd'.\n");
    printf("Press 'q' to quit and let the robot reach its target automatically.\n");

    while (1) {
        printGrid(&robot);

        printf("Command: ");
        scanf(" %c", &input);
        Direction dir = getDirection(input);
        
        if (dir == STOP) {
            break;
        }
        
        moveRobot(&robot, dir);
        printGrid(&robot);
        
        moveTowardsTarget(&robot, &target);
        usleep(500000); // Sleep for 500ms to slow down the movement
    }
    
    printf("Robot has stopped. Final position: (%d, %d)\n", robot.x, robot.y);
    printf("Robot's target position: (%d, %d)\n", target.x, target.y);
    return 0;
}