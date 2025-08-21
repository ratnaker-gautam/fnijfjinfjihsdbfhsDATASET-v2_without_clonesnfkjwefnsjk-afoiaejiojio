//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: random
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define GRID_SIZE 10
#define EMPTY ' '
#define ROBOT 'R'
#define OBSTACLE 'X'

char grid[GRID_SIZE][GRID_SIZE];
int robot_x, robot_y;
bool running = true;

void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }
    robot_x = GRID_SIZE / 2;
    robot_y = GRID_SIZE / 2;
    grid[robot_x][robot_y] = ROBOT;
}

void place_obstacles(int num_obstacles) {
    srand(time(NULL));
    for (int i = 0; i < num_obstacles; i++) {
        int x, y;
        do {
            x = rand() % GRID_SIZE;
            y = rand() % GRID_SIZE;
        } while (grid[x][y] != EMPTY || (x == robot_x && y == robot_y));
        grid[x][y] = OBSTACLE;
    }
}

void display_grid() {
    printf("\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("Robot position: (%d, %d)\n", robot_x, robot_y);
}

void move_robot(char direction) {
    int new_x = robot_x;
    int new_y = robot_y;

    switch (direction) {
        case 'w': new_x--; break; // Move Up
        case 's': new_x++; break; // Move Down
        case 'a': new_y--; break; // Move Left
        case 'd': new_y++; break; // Move Right
        default: printf("Invalid direction! Use 'w', 'a', 's', 'd'.\n"); return;
    }

    if (new_x < 0 || new_x >= GRID_SIZE || new_y < 0 || new_y >= GRID_SIZE) {
        printf("Move out of bounds!\n");
    } else if (grid[new_x][new_y] == OBSTACLE) {
        printf("Cannot move, there is an obstacle!\n");
    } else {
        grid[robot_x][robot_y] = EMPTY; // Clear the old position
        robot_x = new_x;
        robot_y = new_y;
        grid[robot_x][robot_y] = ROBOT; // Set the new position
    }
}

void handle_input() {
    char command;
    while (running) {
        printf("Enter command (w/a/s/d to move, q to quit): ");
        scanf(" %c", &command);
        if (command == 'q') {
            running = false;
        } else {
            move_robot(command);
        }
        display_grid();
    }
}

int main() {
    printf("Welcome to the Robot Movement Control Program!\n");
    initialize_grid();
    place_obstacles(10);
    display_grid();
    handle_input();
    printf("Thank you for using the Robot Movement Control Program. Goodbye!\n");
    return 0;
}