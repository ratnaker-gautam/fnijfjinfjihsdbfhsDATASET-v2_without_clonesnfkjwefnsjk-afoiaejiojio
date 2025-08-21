//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GRID_SIZE 10
#define EMPTY_SPACE '.'
#define OBSTACLE '#'
#define ROBOT_SYMBOL 'R'

typedef struct {
    int x;
    int y;
} Position;

typedef enum {
    MOVE_UP,
    MOVE_DOWN,
    MOVE_LEFT,
    MOVE_RIGHT,
    MOVE_INVALID
} Direction;

char grid[GRID_SIZE][GRID_SIZE];
Position robot;

void initializeGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY_SPACE;
        }
    }
    // Place obstacles
    grid[2][3] = OBSTACLE;
    grid[4][5] = OBSTACLE;
    grid[6][7] = OBSTACLE;

    // Starting position of the robot
    robot.x = 0;
    robot.y = 0;
    grid[robot.x][robot.y] = ROBOT_SYMBOL;
}

void printGrid() {
    system("clear");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("Use WASD to move the robot, Q to quit.\n");
}

Direction getDirection(char input) {
    switch (input) {
        case 'w':
            return MOVE_UP;
        case 's':
            return MOVE_DOWN;
        case 'a':
            return MOVE_LEFT;
        case 'd':
            return MOVE_RIGHT;
        case 'q':
            return MOVE_INVALID;
        default:
            return MOVE_INVALID;
    }
}

int isValidMove(Position newPosition) {
    if (newPosition.x < 0 || newPosition.x >= GRID_SIZE ||
        newPosition.y < 0 || newPosition.y >= GRID_SIZE) {
        return 0; // Out of bounds
    }
    if (grid[newPosition.x][newPosition.y] == OBSTACLE) {
        return 0; // Obstacle in the way
    }
    return 1; // Valid move
}

void updateRobotPosition(Direction dir) {
    Position newPosition = robot;
    switch (dir) {
        case MOVE_UP:
            newPosition.x--;
            break;
        case MOVE_DOWN:
            newPosition.x++;
            break;
        case MOVE_LEFT:
            newPosition.y--;
            break;
        case MOVE_RIGHT:
            newPosition.y++;
            break;
        default:
            return; // Invalid move
    }

    if (isValidMove(newPosition)) {
        grid[robot.x][robot.y] = EMPTY_SPACE; // Clear old position
        robot = newPosition; // Update robot position
        grid[robot.x][robot.y] = ROBOT_SYMBOL; // Set new position
    }
}

int main() {
    char input;
    initializeGrid();

    while (1) {
        printGrid();

        input = getchar();
        getchar(); // Consume newline character
        
        Direction dir = getDirection(input);
        if (dir == MOVE_INVALID) {
            break; // Exit the loop if 'q' is pressed
        }
        updateRobotPosition(dir);
    }

    printf("Robot simulation ended.\n");
    return 0;
}