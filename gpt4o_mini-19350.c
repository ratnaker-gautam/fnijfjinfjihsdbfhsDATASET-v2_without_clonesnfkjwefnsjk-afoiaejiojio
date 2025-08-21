//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define GRID_SIZE 10
#define OBSTACLE 'X'
#define EMPTY ' '
#define ROBOT 'R'

typedef struct {
    int x;
    int y;
} Position;

char grid[GRID_SIZE][GRID_SIZE];
Position robot;

void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (rand() % 10 < 3) {
                grid[i][j] = OBSTACLE;  // 30% chance of obstacle
            } else {
                grid[i][j] = EMPTY;
            }
        }
    }
    // Randomly place the robot
    robot.x = rand() % GRID_SIZE;
    robot.y = rand() % GRID_SIZE;

    // Ensure the robot does not start on an obstacle
    while (grid[robot.x][robot.y] == OBSTACLE) {
        robot.x = rand() % GRID_SIZE;
        robot.y = rand() % GRID_SIZE;
    }
    grid[robot.x][robot.y] = ROBOT;
}

void print_grid() {
    printf("\nPost-Apocalyptic Grid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int is_valid_move(int new_x, int new_y) {
    if (new_x < 0 || new_x >= GRID_SIZE || new_y < 0 || new_y >= GRID_SIZE) {
        return 0; // Out of bounds
    }
    if (grid[new_x][new_y] == OBSTACLE) {
        return 0; // Obstacle in the way
    }
    return 1; // Valid move
}

void move_robot(char direction) {
    int new_x = robot.x;
    int new_y = robot.y;

    switch (direction) {
        case 'w': new_x--; break; // Move up
        case 's': new_x++; break; // Move down
        case 'a': new_y--; break; // Move left
        case 'd': new_y++; break; // Move right
        default:
            printf("Invalid command! Use 'w', 'a', 's', 'd' to move.\n");
            return;
    }

    if (is_valid_move(new_x, new_y)) {
        grid[robot.x][robot.y] = EMPTY; // Clear old position
        robot.x = new_x;
        robot.y = new_y;
        grid[robot.x][robot.y] = ROBOT; // Update new position
        printf("Moved %c to (%d, %d)\n", direction, robot.x, robot.y);
    } else {
        printf("Can't move %c! Obstacle ahead or out of bounds!\n", direction);
    }
}

void simulate_day() {
    // Random events occur during each day
    printf("A new day dawns in the wasteland...\n");
    int event = rand() % 4;
    switch (event) {
        case 0:
            printf("Found a hidden cache, fueling up the robot!\n");
            break;
        case 1:
            printf("Weather worsens, the robot needs to stay put!\n");
            sleep(2);  // Simulate the robot being stuck for a bit
            break;
        case 2:
            printf("Encountered a group of scavengers! Move stealthily!\n");
            move_robot('s');  // Move down stealthily
            break;
        case 3:
            printf("Found remnants of civilization nearby, gaining intel!\n");
            break;
    }
}

int main() {
    srand(time(NULL));
    initialize_grid();
    print_grid();

    char command;
    while (1) {
        printf("Enter command (w/a/s/d to move, 'q' to quit): ");
        command = getchar();
        getchar(); // Clear the newline

        if (command == 'q') {
            printf("Shutting down the robot. Until next time...\n");
            break;
        }
        
        move_robot(command);
        print_grid();
        simulate_day();
    }
    
    return 0;
}