//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define GRID_SIZE 10
#define EMPTY ' '
#define ROBOT 'R'
#define OBSTACLE 'X'

// Struct to represent the robot
typedef struct {
    int x;
    int y;
} Robot;

// Function to initialize the robot's position
void initializeRobot(Robot* robot) {
    robot->x = GRID_SIZE / 2;
    robot->y = GRID_SIZE / 2;
}

// Function to draw the grid
void drawGrid(char grid[GRID_SIZE][GRID_SIZE], Robot robot) {
    system("clear"); // Clear the terminal
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot.x && j == robot.y) {
                printf("%c ", ROBOT);
            } else {
                printf("%c ", grid[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to set up obstacles
void setupObstacles(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }
    // Manually set obstacles
    grid[1][1] = OBSTACLE;
    grid[2][3] = OBSTACLE;
    grid[5][5] = OBSTACLE;
}

// Function to check for collisions
int isCollision(char grid[GRID_SIZE][GRID_SIZE], int newX, int newY) {
    return newX < 0 || newX >= GRID_SIZE || newY < 0 || newY >= GRID_SIZE || 
           grid[newX][newY] == OBSTACLE;
}

// Function to get character input without waiting for Enter
int getch(void) {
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

// Main function
int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    Robot robot;
    char command;

    initializeRobot(&robot);
    setupObstacles(grid);
    
    while (1) {
        drawGrid(grid, robot);
        printf("Enter command (W: Up, A: Left, S: Down, D: Right, Q: Quit): ");
        
        command = getch();

        if (command == 'Q' || command == 'q') {
            break;
        }

        int newX = robot.x;
        int newY = robot.y;

        switch (command) {
            case 'W':
            case 'w':
                newX--;
                break;
            case 'S':
            case 's':
                newX++;
                break;
            case 'A':
            case 'a':
                newY--;
                break;
            case 'D':
            case 'd':
                newY++;
                break;
            default:
                printf("Invalid command. Please try again.\n");
                continue;
        }

        if (!isCollision(grid, newX, newY)) {
            robot.x = newX;
            robot.y = newY;
        } else {
            printf("Collision! Cannot move in that direction.\n");
        }
        
        usleep(500000); // Sleep for half a second for smoother movement
    }

    printf("Exiting program. Bye!\n");
    return 0;
}