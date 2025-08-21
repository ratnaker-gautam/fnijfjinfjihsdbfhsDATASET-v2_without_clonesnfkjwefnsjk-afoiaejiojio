//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GRID_SIZE 10
#define EMPTY ' '
#define ROBOT 'R'
#define TARGET 'T'

typedef struct {
    int x;
    int y;
} Position;

char grid[GRID_SIZE][GRID_SIZE];
Position robot_pos;
Position target_pos;

void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }
}

void print_grid() {
    system("clear"); // Clear the screen
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void place_robot() {
    robot_pos.x = 0;
    robot_pos.y = 0;
    grid[robot_pos.x][robot_pos.y] = ROBOT;
}

void place_target() {
    target_pos.x = GRID_SIZE - 1;
    target_pos.y = GRID_SIZE - 1;
    grid[target_pos.x][target_pos.y] = TARGET;
}

int move_robot(int x, int y) {
    if (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE) {
        grid[robot_pos.x][robot_pos.y] = EMPTY;  // Clear old position
        robot_pos.x = x;  // Update position
        robot_pos.y = y;  // Update position
        grid[robot_pos.x][robot_pos.y] = ROBOT;  // Set new position
        return 1;  // Move successful
    }
    return 0;  // Move out of bounds
}

void move_towards_target() {
    if (robot_pos.x < target_pos.x) {
        move_robot(robot_pos.x + 1, robot_pos.y);
    } else if (robot_pos.x > target_pos.x) {
        move_robot(robot_pos.x - 1, robot_pos.y);
    }
    
    if (robot_pos.y < target_pos.y) {
        move_robot(robot_pos.x, robot_pos.y + 1);
    } else if (robot_pos.y > target_pos.y) {
        move_robot(robot_pos.x, robot_pos.y - 1);
    }
}

int main() {
    initialize_grid();
    place_robot();
    place_target();

    while (robot_pos.x != target_pos.x || robot_pos.y != target_pos.y) {
        print_grid();
        sleep(1);  // Wait a second before moving
        move_towards_target();
    }

    print_grid();
    printf("Robot has reached the target!\n");

    return 0;
}