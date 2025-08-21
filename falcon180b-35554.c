//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 10
#define NUM_OBSTACLES 5

// Define the coordinates of the obstacles
int obstacles[NUM_OBSTACLES][2] = {{1, 2}, {3, 4}, {5, 6}, {7, 8}, {9, 10}};

// Define the starting position of the robot
int robot_row = 0;
int robot_col = 0;

// Define the direction of the robot
int robot_dir = 0;

// Define the speed of the robot
int robot_speed = 5;

// Define the function to move the robot
void move_robot(int dir) {
    switch (dir) {
        case 0:
            robot_row++;
            break;
        case 1:
            robot_col++;
            break;
        case 2:
            robot_row--;
            break;
        case 3:
            robot_col--;
            break;
    }
}

// Define the function to check for obstacles
int check_obstacle(int row, int col) {
    for (int i = 0; i < NUM_OBSTACLES; i++) {
        if (obstacles[i][0] == row && obstacles[i][1] == col) {
            return 1;
        }
    }
    return 0;
}

// Define the function to check for out of bounds
int check_bounds(int row, int col) {
    if (row < 0 || row >= NUM_ROWS || col < 0 || col >= NUM_COLS) {
        return 1;
    }
    return 0;
}

// Define the function to print the maze
void print_maze() {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (i == robot_row && j == robot_col) {
                printf("R");
            } else if (check_obstacle(i, j)) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Define the function to generate the maze
void generate_maze() {
    srand(time(NULL));
    for (int i = 0; i < NUM_OBSTACLES; i++) {
        int row = rand() % NUM_ROWS;
        int col = rand() % NUM_COLS;
        while (check_obstacle(row, col)) {
            row = rand() % NUM_ROWS;
            col = rand() % NUM_COLS;
        }
        obstacles[i][0] = row;
        obstacles[i][1] = col;
    }
}

// Define the main function
int main() {
    generate_maze();
    print_maze();

    while (1) {
        int input;
        printf("Enter the direction to move (0-3): ");
        scanf("%d", &input);

        if (input >= 0 && input <= 3) {
            move_robot(input);
            if (check_obstacle(robot_row, robot_col)) {
                printf("You hit an obstacle!\n");
                break;
            }
            if (check_bounds(robot_row, robot_col)) {
                printf("You fell off the maze!\n");
                break;
            }
        } else {
            printf("Invalid input.\n");
        }
        print_maze();
    }

    return 0;
}