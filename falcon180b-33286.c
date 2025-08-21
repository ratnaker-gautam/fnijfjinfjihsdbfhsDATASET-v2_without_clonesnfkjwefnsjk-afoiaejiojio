//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5

// Define the robot's position
int robot_row = 0;
int robot_col = 0;

// Define the maze
int maze[ROWS][COLS] = {
    {1, 1, 1, 1, 1},
    {1, 0, 0, 0, 1},
    {1, 1, 0, 1, 1},
    {1, 0, 1, 0, 1},
    {1, 1, 1, 1, 1}
};

// Define the directions
int dx[4] = {0, 1, 0, -1};
int dy[4] = {1, 0, -1, 0};

// Define the robot's speed
int robot_speed = 1;

// Define the robot's movement
void robot_move(int direction) {
    int new_row = robot_row;
    int new_col = robot_col;

    switch (direction) {
        case 0: // Up
            new_row--;
            break;
        case 1: // Right
            new_col++;
            break;
        case 2: // Down
            new_row++;
            break;
        case 3: // Left
            new_col--;
            break;
    }

    // Check if the new position is valid
    if (new_row >= 0 && new_row < ROWS && new_col >= 0 && new_col < COLS) {
        if (maze[new_row][new_col] == 1) {
            printf("The robot hit a wall.\n");
        } else {
            robot_row = new_row;
            robot_col = new_col;
        }
    } else {
        printf("The robot went out of bounds.\n");
    }
}

// Define the robot's movement with random turns
void robot_move_random() {
    int direction = rand() % 4;
    robot_move(direction);
}

// Define the robot's movement with random turns and speed
void robot_move_random_speed() {
    int direction = rand() % 4;
    int speed = rand() % 3 + 1;

    for (int i = 0; i < speed; i++) {
        robot_move_random();
    }
}

// Define the robot's movement with random turns, speed, and pauses
void robot_move_random_speed_pause() {
    int direction = rand() % 4;
    int speed = rand() % 3 + 1;
    int pause = rand() % 3 + 1;

    for (int i = 0; i < speed; i++) {
        robot_move_random();
    }

    for (int i = 0; i < pause; i++) {
        printf("The robot is pausing.\n");
        fflush(stdout);
        usleep(100000);
    }
}

// Define the main function
int main() {
    srand(time(NULL));

    // Test the robot's movement with random turns
    for (int i = 0; i < 10; i++) {
        robot_move_random();
    }

    // Test the robot's movement with random turns and speed
    for (int i = 0; i < 10; i++) {
        robot_move_random_speed();
    }

    // Test the robot's movement with random turns, speed, and pauses
    for (int i = 0; i < 10; i++) {
        robot_move_random_speed_pause();
    }

    return 0;
}