//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

#define GRID_SIZE 10
#define START_POSITION_X 0
#define START_POSITION_Y 0
#define TOTAL_STEPS 30

typedef struct {
    int x;
    int y;
} Position;

void initializeGrid(char grid[GRID_SIZE][GRID_SIZE]);
void printGrid(char grid[GRID_SIZE][GRID_SIZE], Position pos);
bool isValidMove(Position pos);
void moveRobot(Position *pos, char direction);
void clearScreen();
void randomMovement(Position *pos);
void rules();

int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    Position robotPos = { START_POSITION_X, START_POSITION_Y };
    initializeGrid(grid);
    
    rules();
    
    for (int step = 0; step < TOTAL_STEPS; step++) {
        clearScreen();
        randomMovement(&robotPos);
        printGrid(grid, robotPos);
        usleep(500000); // Wait half a second before next move
    }

    printf("Robot has completed the journey!\n");
    return 0;
}

void initializeGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
}

void printGrid(char grid[GRID_SIZE][GRID_SIZE], Position pos) {
    grid[pos.y][pos.x] = 'R';
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    grid[pos.y][pos.x] = '.'; // Reset position for next print
}

bool isValidMove(Position pos) {
    return pos.x >= 0 && pos.x < GRID_SIZE && pos.y >= 0 && pos.y < GRID_SIZE;
}

void moveRobot(Position *pos, char direction) {
    switch (direction) {
        case 'U':
            pos->y--;
            break;
        case 'D':
            pos->y++;
            break;
        case 'L':
            pos->x--;
            break;
        case 'R':
            pos->x++;
            break;
    }
}

void clearScreen() {
    printf("\033[H\033[J");
}

void randomMovement(Position *pos) {
    char directions[4] = {'U', 'D', 'L', 'R'};
    char randomDirection = directions[rand() % 4];

    Position newPos = *pos;
    moveRobot(&newPos, randomDirection);
    
    if (isValidMove(newPos)) {
        *pos = newPos;
    }
}

void rules() {
    printf("Welcome to the Robot Movement Simulation!\n");
    printf("Rules of the Simulation:\n");
    printf("1. The robot starts at the position (0, 0) in a 10x10 grid.\n");
    printf("2. The robot will move randomly in up, down, left, or right directions.\n");
    printf("3. Each step will be displayed, and the robot will be represented as 'R'.\n");
    printf("4. Movement will continue for a total of 30 steps.\n");
    printf("5. Press Ctrl+C to stop the simulation at any time.\n\n");
    printf("Let's Get Started!\n");
    sleep(2); // Adding a delay before the simulation starts
}