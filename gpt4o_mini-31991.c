//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

#define GRID_SIZE 10
#define OBSTACLES 15

typedef struct {
    int x;
    int y;
} Position;

void initialize_grid(char grid[GRID_SIZE][GRID_SIZE], Position *obstacles, int num_obstacles);
void print_grid(char grid[GRID_SIZE][GRID_SIZE], Position robot);
bool move_robot(char grid[GRID_SIZE][GRID_SIZE], Position *robot, char direction);

int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    Position robot = {0, 0}; // Start at top-left corner
    Position obstacles[OBSTACLES];
    char command;

    initialize_grid(grid, obstacles, OBSTACLES);
    
    while (true) {
        print_grid(grid, robot);
        printf("Enter movement command (W/A/S/D) or Q to quit: ");
        scanf(" %c", &command);

        if (command == 'Q' || command == 'q') {
            printf("Exiting the program.\n");
            break;
        }

        switch (command) {
            case 'W': case 'w':
                move_robot(grid, &robot, 'U'); // 'U' for Up
                break;
            case 'A': case 'a':
                move_robot(grid, &robot, 'L'); // 'L' for Left
                break;
            case 'S': case 's':
                move_robot(grid, &robot, 'D'); // 'D' for Down
                break;
            case 'D': case 'd':
                move_robot(grid, &robot, 'R'); // 'R' for Right
                break;
            default:
                printf("Invalid command! Use W/A/S/D or Q to quit.\n");
                break;
        }
        usleep(500000); // Slow the loop down for better readability.
    }
    
    return 0;
}

void initialize_grid(char grid[GRID_SIZE][GRID_SIZE], Position *obstacles, int num_obstacles) {
    for (int i = 0; i < GRID_SIZE; i++)
        for (int j = 0; j < GRID_SIZE; j++)
            grid[i][j] = '.'; // Fill with empty spaces
    
    for (int i = 0; i < num_obstacles; i++) {
        int x, y;
        do {
            x = rand() % GRID_SIZE;
            y = rand() % GRID_SIZE;
        } while (grid[x][y] != '.'); // Ensure we don't overlap with robot
        grid[x][y] = '#'; // Place an obstacle
        obstacles[i] = (Position){x, y};
    }
}

void print_grid(char grid[GRID_SIZE][GRID_SIZE], Position robot) {
    system("clear"); // Use clear to refresh the grid in the console
    grid[robot.x][robot.y] = 'R'; // Mark robot position as 'R'
    
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    
    grid[robot.x][robot.y] = '.'; // Reset position for next print
}

bool move_robot(char grid[GRID_SIZE][GRID_SIZE], Position *robot, char direction) {
    int new_x = robot->x;
    int new_y = robot->y;

    switch (direction) {
        case 'U': new_x--; break; // Move up
        case 'D': new_x++; break; // Move down
        case 'L': new_y--; break; // Move left
        case 'R': new_y++; break; // Move right
    }

    if (new_x >= 0 && new_x < GRID_SIZE && new_y >= 0 && new_y < GRID_SIZE) {
        if (grid[new_x][new_y] == '.') { // Empty space
            robot->x = new_x;
            robot->y = new_y;
            return true;
        } else {
            printf("Move blocked by an obstacle!\n");
            return false; // There is an obstacle
        }
    } else {
        printf("Invalid move! Out of bounds.\n");
        return false; // Out of bounds
    }
}