//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MOVE_FORWARD 'W'
#define MOVE_BACKWARD 'S'
#define TURN_LEFT 'A'
#define TURN_RIGHT 'D'
#define STOP 'X'

typedef struct {
    int x; // x position
    int y; // y position
    int orientation; // 0: North, 1: East, 2: South, 3: West
} Robot;

void initializeRobot(Robot* robot) {
    robot->x = 0;
    robot->y = 0;
    robot->orientation = 0;
    printf("Robot initialized at position (%d, %d) facing North.\n", robot->x, robot->y);
}

void displayPosition(Robot* robot) {
    printf("Robot is now at position (%d, %d) facing ", robot->x, robot->y);
    switch (robot->orientation) {
        case 0: printf("North\n"); break;
        case 1: printf("East\n"); break;
        case 2: printf("South\n"); break;
        case 3: printf("West\n"); break;
    }
}

void moveForward(Robot* robot) {
    if (robot->orientation == 0) robot->y++;
    else if (robot->orientation == 1) robot->x++;
    else if (robot->orientation == 2) robot->y--;
    else if (robot->orientation == 3) robot->x--;
    printf("Moved forward. ");
    displayPosition(robot);
}

void moveBackward(Robot* robot) {
    if (robot->orientation == 0) robot->y--;
    else if (robot->orientation == 1) robot->x--;
    else if (robot->orientation == 2) robot->y++;
    else if (robot->orientation == 3) robot->x++;
    printf("Moved backward. ");
    displayPosition(robot);
}

void turnLeft(Robot* robot) {
    robot->orientation = (robot->orientation + 3) % 4;
    printf("Turned left. ");
    displayPosition(robot);
}

void turnRight(Robot* robot) {
    robot->orientation = (robot->orientation + 1) % 4;
    printf("Turned right. ");
    displayPosition(robot);
}

void stop(Robot* robot) {
    printf("Robot stopped at position (%d, %d).\n", robot->x, robot->y);
}

int main() {
    Robot robot;
    initializeRobot(&robot);
    
    char command;
    printf("Control the robot with commands (W: Forward, S: Backward, A: Left, D: Right, X: Stop):\n");

    while (1) {
        command = getchar();
        getchar(); // Consume the newline

        switch (command) {
            case MOVE_FORWARD:
                moveForward(&robot);
                break;
            case MOVE_BACKWARD:
                moveBackward(&robot);
                break;
            case TURN_LEFT:
                turnLeft(&robot);
                break;
            case TURN_RIGHT:
                turnRight(&robot);
                break;
            case STOP:
                stop(&robot);
                return 0;
            default:
                printf("Invalid command! Please try again.\n");
        }
        usleep(200000); // Pause for 200ms for better user experience
        printf("Enter your command: ");
    }
    
    return 0;
}