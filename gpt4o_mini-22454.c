//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <termios.h>
#include <fcntl.h>

#define MAX_X 10
#define MAX_Y 10
#define ROBOT_INIT_X 0
#define ROBOT_INIT_Y 0

typedef struct {
    int x;
    int y;
} Robot;

Robot robot;

void initializeRobot() {
    robot.x = ROBOT_INIT_X;
    robot.y = ROBOT_INIT_Y;
}

void clearScreen() {
    printf("\033[H\033[J");
}

void displayRobot() {
    clearScreen();
    for (int i = 0; i < MAX_Y; ++i) {
        for (int j = 0; j < MAX_X; ++j) {
            if (i == robot.y && j == robot.x) {
                printf("R ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
    printf("Robot coordinates: (%d, %d)\n", robot.x, robot.y);
    printf("Use WASD to move the robot. Press 'q' to quit.\n");
}

int getKeypress() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void moveRobot(char direction) {
    switch (direction) {
        case 'w':
        case 'W':
            if (robot.y > 0) robot.y--;
            break;
        case 's':
        case 'S':
            if (robot.y < MAX_Y - 1) robot.y++;
            break;
        case 'a':
        case 'A':
            if (robot.x > 0) robot.x--;
            break;
        case 'd':
        case 'D':
            if (robot.x < MAX_X - 1) robot.x++;
            break;
        default:
            break;
    }
}

void signalHandler(int signum) {
    printf("Exiting program...\n");
    exit(0);
}

int main() {
    signal(SIGINT, signalHandler);
    initializeRobot();
    
    char input;
    while (1) {
        displayRobot();
        input = getKeypress();
        if (input == 'q' || input == 'Q') {
            break;
        }
        moveRobot(input);
    }
    
    return 0;
}