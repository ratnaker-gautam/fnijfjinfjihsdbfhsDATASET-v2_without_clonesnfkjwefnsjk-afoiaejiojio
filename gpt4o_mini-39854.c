//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define FORWARD 1
#define BACKWARD 2
#define LEFT 3
#define RIGHT 4
#define STOP 0

typedef struct {
    int x;
    int y;
    int direction; // 0: North, 1: East, 2: South, 3: West
} Robot;

void initializeRobot(Robot *robot) {
    robot->x = 0;
    robot->y = 0;
    robot->direction = 0; // Start facing North
}

void printRobotPosition(Robot *robot) {
    printf("Robot Position: (%d, %d), Facing: ", robot->x, robot->y);
    switch (robot->direction) {
        case 0: printf("North\n"); break;
        case 1: printf("East\n"); break;
        case 2: printf("South\n"); break;
        case 3: printf("West\n"); break;
        default: printf("Unknown\n"); break;
    }
}

void moveRobot(Robot *robot, int command) {
    switch (command) {
        case FORWARD:
            switch (robot->direction) {
                case 0: robot->y++; break;
                case 1: robot->x++; break;
                case 2: robot->y--; break;
                case 3: robot->x--; break;
            }
            break;
        case BACKWARD:
            switch (robot->direction) {
                case 0: robot->y--; break;
                case 1: robot->x--; break;
                case 2: robot->y++; break;
                case 3: robot->x++; break;
            }
            break;
        case LEFT:
            robot->direction = (robot->direction + 3) % 4; // Turn left
            break;
        case RIGHT:
            robot->direction = (robot->direction + 1) % 4; // Turn right
            break;
        case STOP:
            printf("Robot Stopped\n");
            return;
        default:
            printf("Invalid command\n");
            return;
    }
    printRobotPosition(robot);
}

int main() {
    Robot myRobot;
    initializeRobot(&myRobot);

    srand(time(NULL));
    int commands[] = {FORWARD, BACKWARD, LEFT, RIGHT, STOP};
    int commandCount = sizeof(commands) / sizeof(commands[0]);
    
    for (int i = 0; i < 10; i++) {
        int command = commands[rand() % (commandCount - 1)];
        moveRobot(&myRobot, command);
        sleep(1); // Pause for clarity in movements
    }
    
    return 0;
}