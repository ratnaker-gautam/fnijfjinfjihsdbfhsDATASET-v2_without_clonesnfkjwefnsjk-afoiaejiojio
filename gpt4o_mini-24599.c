//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define GRID_SIZE 10
#define EMPTY ' '
#define ROBOT 'R'
#define TARGET 'T'

struct Robot {
    int x;
    int y;
};

void initializeGrid(char grid[GRID_SIZE][GRID_SIZE], struct Robot *robot, struct Robot *target) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }
    robot->x = 0;
    robot->y = 0;
    target->x = GRID_SIZE - 1;
    target->y = GRID_SIZE - 1;
    grid[robot->x][robot->y] = ROBOT;
    grid[target->x][target->y] = TARGET;
}

void printGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    printf("\033[H\033[J");  // Clear screen
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\nUse WASD to move the robot (R) to the target (T). Press 'q' to quit.\n");
}

char getInput() {
    struct termios oldt, newt;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void moveRobot(char grid[GRID_SIZE][GRID_SIZE], struct Robot *robot, char direction) {
    grid[robot->x][robot->y] = EMPTY; // Clear current position
    switch (direction) {
        case 'w': // move up
            if (robot->x > 0) robot->x--;
            break;
        case 's': // move down
            if (robot->x < GRID_SIZE - 1) robot->x++;
            break;
        case 'a': // move left
            if (robot->y > 0) robot->y--;
            break;
        case 'd': // move right
            if (robot->y < GRID_SIZE - 1) robot->y++;
            break;
        default: // invalid input, don't move
            break;
    }
    grid[robot->x][robot->y] = ROBOT; // Set new position
}

int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    struct Robot robot, target;
    initializeGrid(grid, &robot, &target);
    
    while (1) {
        printGrid(grid);
        char input = getInput();
        
        if (input == 'q') {
            break; // Exit on 'q'
        }
        
        moveRobot(grid, &robot, input);
        
        // Check for target reach
        if (robot.x == target.x && robot.y == target.y) {
            printGrid(grid);
            printf("Congratulations! You reached the target!\n");
            break;
        }
    }
    
    printf("Exiting the program. Goodbye!\n");
    return 0;
}