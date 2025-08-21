//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Robot;

void initialize_grid(char grid[GRID_SIZE][GRID_SIZE], Robot *robot) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
    grid[robot->x][robot->y] = 'R'; // Place the robot
}

void display_grid(char grid[GRID_SIZE][GRID_SIZE]) {
    printf("\nGrid Status:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void move_robot(char grid[GRID_SIZE][GRID_SIZE], Robot *robot, char direction) {
    grid[robot->x][robot->y] = '.'; // Clear the robot's current position

    switch (direction) {
        case 'w':
            if (robot->x > 0) robot->x--;
            break;
        case 'a':
            if (robot->y > 0) robot->y--;
            break;
        case 's':
            if (robot->x < GRID_SIZE - 1) robot->x++;
            break;
        case 'd':
            if (robot->y < GRID_SIZE - 1) robot->y++;
            break;
        default:
            printf("Invalid command! Use w/a/s/d to move.\n");
            break;
    }

    grid[robot->x][robot->y] = 'R'; // Place the robot in its new position
}

int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    Robot robot = {GRID_SIZE / 2, GRID_SIZE / 2}; // Start in the middle of the grid
    char command;

    initialize_grid(grid, &robot);
    display_grid(grid);

    printf("Control the robot with: w (up), s (down), a (left), d (right), q (quit)\n");

    while (1) {
        printf("Enter command: ");
        command = getchar();
        while (getchar() != '\n'); // Clear input buffer

        if (command == 'q') {
            break;
        }

        move_robot(grid, &robot, command);
        display_grid(grid);
    }

    printf("Exiting program.\n");
    return 0;
}