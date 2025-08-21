//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define GRID_SIZE 10
#define MAX_STEPS 50

typedef enum {UP, DOWN, LEFT, RIGHT} Direction;

typedef struct {
    int x;
    int y;
} Position;

void initialize_grid(char grid[GRID_SIZE][GRID_SIZE]);
void print_grid(char grid[GRID_SIZE][GRID_SIZE], Position robot);
Position move_robot(Position robot, Direction dir);
Direction random_direction();
void update_grid(char grid[GRID_SIZE][GRID_SIZE], Position robot);

int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    Position robot = {GRID_SIZE / 2, GRID_SIZE / 2}; // Start in the middle of the grid
    srand(time(NULL));

    initialize_grid(grid);

    for (int step = 0; step < MAX_STEPS; step++) {
        update_grid(grid, robot);
        printf("Step %d:\n", step + 1);
        print_grid(grid, robot);
        printf("\n");

        Direction dir = random_direction();
        robot = move_robot(robot, dir);

        // Limit the robot to stay within grid boundaries
        if (robot.x < 0) robot.x = 0;
        if (robot.x >= GRID_SIZE) robot.x = GRID_SIZE - 1;
        if (robot.y < 0) robot.y = 0;
        if (robot.y >= GRID_SIZE) robot.y = GRID_SIZE - 1;

        sleep(1); // Slow down the output for better visualization
    }

    printf("Ending position of the robot: (%d, %d)\n", robot.x, robot.y);
    return 0;
}

void initialize_grid(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
}

void print_grid(char grid[GRID_SIZE][GRID_SIZE], Position robot) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot.x && j == robot.y) {
                printf("R "); // Display robot's position
            } else {
                printf("%c ", grid[i][j]);
            }
        }
        printf("\n");
    }
}

Position move_robot(Position robot, Direction dir) {
    switch (dir) {
        case UP:    robot.x--; break;
        case DOWN:  robot.x++; break;
        case LEFT:  robot.y--; break;
        case RIGHT: robot.y++; break;
    }
    return robot;
}

Direction random_direction() {
    return rand() % 4; // Return a random direction
}

void update_grid(char grid[GRID_SIZE][GRID_SIZE], Position robot) {
    // Mark the last position of the robot
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] == 'R') {
                grid[i][j] = '.'; // Reset previous position
            }
        }
    }
    grid[robot.x][robot.y] = 'R'; // Update new position
}