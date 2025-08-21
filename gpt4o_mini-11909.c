//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GRID_SIZE 10
#define EMPTY ' '
#define ROBOT 'R'
#define TARGET 'T'

char grid[GRID_SIZE][GRID_SIZE];
int robot_x = 0;
int robot_y = 0;

void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }
    robot_x = rand() % GRID_SIZE;
    robot_y = rand() % GRID_SIZE;
    grid[robot_x][robot_y] = ROBOT;

    // Randomly place a target on the grid that is not the robot's position
    int target_x, target_y;
    do {
        target_x = rand() % GRID_SIZE;
        target_y = rand() % GRID_SIZE;
    } while (target_x == robot_x && target_y == robot_y);
    grid[target_x][target_y] = TARGET;

    printf("Welcome to the Happy Robot Movement Game!\n");
    printf("The robot is at (%d, %d) and needs to reach the target!\n", robot_x, robot_y);
}

void print_grid() {
    printf("\nGrid State:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("[%c]", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void move_robot(int new_x, int new_y) {
    grid[robot_x][robot_y] = EMPTY; // Clear the old position
    robot_x = new_x;
    robot_y = new_y;
    grid[robot_x][robot_y] = ROBOT; // Update to new position
}

int is_within_bounds(int x, int y) {
    return x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE;
}

void happy_move(int direction) {
    int new_x = robot_x;
    int new_y = robot_y;

    switch (direction) {
        case 0: // Move Up
            new_x--;
            break;
        case 1: // Move Down
            new_x++;
            break;
        case 2: // Move Left
            new_y--;
            break;
        case 3: // Move Right
            new_y++;
            break;
        default:
            printf("Invalid move direction!\n");
            return;
    }

    if (is_within_bounds(new_x, new_y)) {
        move_robot(new_x, new_y);
        printf("Happy robot moved to (%d, %d)!\n", new_x, new_y);
    } else {
        printf("Oops! The robot can't move out of bounds!\n");
    }

    print_grid();
}

int check_target_reached() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] == TARGET && robot_x == i && robot_y == j) {
                return 1; // Target reached
            }
        }
    }
    return 0; // Target not reached
}

void game_loop() {
    while (1) {
        if (check_target_reached()) {
            printf("Hooray! The robot has reached the target!\n");
            break;
        }

        printf("Enter move direction (0:Up, 1:Down, 2:Left, 3:Right): ");
        int move_dir;
        scanf("%d", &move_dir);
        happy_move(move_dir);
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    print_grid();
    game_loop();
    printf("Thanks for playing the Happy Robot Movement Game!\n");
    return 0;
}