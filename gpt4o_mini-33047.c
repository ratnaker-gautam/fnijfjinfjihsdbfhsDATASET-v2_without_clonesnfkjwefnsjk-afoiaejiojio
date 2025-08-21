//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GRID_SIZE 5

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
    system("clear");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (robot_pos.x == i && robot_pos.y == j) {
                printf("R ");
            } else {
                printf("%c ", grid[i][j]);
            }
        }
        printf("\n");
    }
}

int move_robot(Position *robot_pos, char direction) {
    switch (direction) {
        case 'w': // Move Up
            if (robot_pos->x > 0) {
                robot_pos->x--;
                return 1;
            }
            break;
        case 's': // Move Down
            if (robot_pos->x < GRID_SIZE - 1) {
                robot_pos->x++;
                return 1;
            }
            break;
        case 'a': // Move Left
            if (robot_pos->y > 0) {
                robot_pos->y--;
                return 1;
            }
            break;
        case 'd': // Move Right
            if (robot_pos->y < GRID_SIZE - 1) {
                robot_pos->y++;
                return 1;
            }
            break;
        default:
            return 0; // Invalid direction
    }
    return 0; // Movement not successful
}

void robot_control() {
    Position robot_pos = {0, 0};
    char grid[GRID_SIZE][GRID_SIZE];
    char command;
    int is_running = 1;

    initialize_grid(grid);

    printf("Welcome to Robot Movement Control\n");
    printf("Commands: (w - Up, s - Down, a - Left, d - Right, q - Quit)\n");

    while (is_running) {
        display_grid(grid, robot_pos);
        printf("Enter command: ");
        command = getchar();
        while (getchar() != '\n'); // Clear input buffer

        switch (command) {
            case 'w':
            case 's':
            case 'a':
            case 'd':
                if (!move_robot(&robot_pos, command)) {
                    printf("Move blocked!\n");
                }
                break;
            case 'q':
                is_running = 0;
                break;
            default:
                printf("Invalid command! Try again.\n");
                break;
        }
        usleep(200000); // Sleep for 200 milliseconds
    }
    
    printf("Exiting Robot Movement Control. Goodbye!\n");
}

int main() {
    robot_control();
    return 0;
}