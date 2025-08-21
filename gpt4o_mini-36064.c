//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GRID_SIZE 10
#define UP 'w'
#define DOWN 's'
#define LEFT 'a'
#define RIGHT 'd'
#define EXIT 'x'

typedef struct {
    int x;
    int y;
} Robot;

void initialize_grid(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
}

void display_grid(char grid[GRID_SIZE][GRID_SIZE], Robot robot) {
    system("clear"); // Clear screen (Linux)
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot.y && j == robot.x) {
                printf("R "); // Robot's position
            } else {
                printf("%c ", grid[i][j]);
            }
        }
        printf("\n");
    }
}

void move_robot(Robot *robot, char direction) {
    switch (direction) {
        case UP:
            if (robot->y > 0) robot->y--;
            break;
        case DOWN:
            if (robot->y < GRID_SIZE - 1) robot->y++;
            break;
        case LEFT:
            if (robot->x > 0) robot->x--;
            break;
        case RIGHT:
            if (robot->x < GRID_SIZE - 1) robot->x++;
            break;
        case EXIT:
            exit(0);
        default:
            break;
    }
}

int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    Robot robot = {0, 0}; // Initial position of the robot
    char command;

    initialize_grid(grid);

    while (1) {
        display_grid(grid, robot);
        printf("Move the robot (w/a/s/d) or exit (x): ");
        command = getchar();
        getchar(); // Consume newline character

        move_robot(&robot, command);
    }

    return 0;
}