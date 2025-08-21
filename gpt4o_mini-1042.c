//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GRID_SIZE 10
#define UP 'w'
#define DOWN 's'
#define LEFT 'a'
#define RIGHT 'd'
#define QUIT 'q'

typedef struct {
    int x;
    int y;
} Position;

void initialize_grid(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
}

void display_grid(char grid[GRID_SIZE][GRID_SIZE], Position robot_pos) {
    system("clear"); // Use "cls" for Windows; "clear" for Linux
    grid[robot_pos.y][robot_pos.x] = 'R'; // Mark the robot's position

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    grid[robot_pos.y][robot_pos.x] = '.'; // Reset the robot's position
}

void move_robot(Position *robot_pos, char direction) {
    switch (direction) {
        case UP:
            if (robot_pos->y > 0) robot_pos->y--;
            break;
        case DOWN:
            if (robot_pos->y < GRID_SIZE - 1) robot_pos->y++;
            break;
        case LEFT:
            if (robot_pos->x > 0) robot_pos->x--;
            break;
        case RIGHT:
            if (robot_pos->x < GRID_SIZE - 1) robot_pos->x++;
            break;
        default:
            printf("Invalid command!\n");
            break;
    }
}

int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    Position robot_pos = {0, 0};
    char command;

    initialize_grid(grid);

    printf("Welcome to the Robot Movement Control Program!\n");
    printf("Control the robot using 'w' (up), 's' (down), 'a' (left), 'd' (right).\n");
    printf("Press 'q' to quit the program.\n");

    while (1) {
        display_grid(grid, robot_pos);
        printf("Enter command: ");
        command = getchar();
        while (getchar() != '\n'); // Clear the newline from the input buffer

        if (command == QUIT) {
            printf("Quitting the program.\n");
            break;
        }

        move_robot(&robot_pos, command);
    }

    return 0;
}