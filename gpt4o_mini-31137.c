//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <stdbool.h>

#define GRID_SIZE 10
#define UP 'w'
#define DOWN 's'
#define LEFT 'a'
#define RIGHT 'd'
#define QUIT 'q'

typedef struct {
    int x;
    int y;
} Robot;

void initialize_grid(char grid[GRID_SIZE][GRID_SIZE]);
void print_grid(char grid[GRID_SIZE][GRID_SIZE], Robot robot);
void move_robot(Robot *robot, char direction);
bool is_within_bounds(int x, int y);
bool is_valid_move(char grid[GRID_SIZE][GRID_SIZE], Robot robot);
void run_simulation();

int main() {
    run_simulation();
    return 0;
}

void run_simulation() {
    char grid[GRID_SIZE][GRID_SIZE];
    Robot robot = {GRID_SIZE / 2, GRID_SIZE / 2}; // Start in the middle of the grid
    char command;

    initialize_grid(grid);

    printf("Welcome to the Robot Movement Simulator!\n");
    printf("Use 'w' for up, 's' for down, 'a' for left, 'd' for right. 'q' to quit.\n");

    while (true) {
        print_grid(grid, robot);
        printf("Enter command: ");
        command = getchar();
        while (getchar() != '\n'); // Clear the input buffer

        if (command == QUIT) {
            printf("Exiting the simulation. Goodbye!\n");
            break;
        }

        move_robot(&robot, command);
        if (!is_valid_move(grid, robot)) {
            printf("Invalid move! Please try again.\n");
        }
    }
}

void initialize_grid(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
}

void print_grid(char grid[GRID_SIZE][GRID_SIZE], Robot robot) {
    system("clear"); // For Unix-based systems
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot.y && j == robot.x) {
                printf("R "); // Representing the Robot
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
            robot->y -= 1;
            break;
        case DOWN:
            robot->y += 1;
            break;
        case LEFT:
            robot->x -= 1;
            break;
        case RIGHT:
            robot->x += 1;
            break;
        default:
            printf("Invalid input!\n");
            break;
    }
}

bool is_within_bounds(int x, int y) {
    return x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE;
}

bool is_valid_move(char grid[GRID_SIZE][GRID_SIZE], Robot robot) {
    return is_within_bounds(robot.x, robot.y);
}