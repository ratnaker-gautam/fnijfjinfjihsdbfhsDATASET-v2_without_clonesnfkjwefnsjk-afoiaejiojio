//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define NUM_ROBOTS 2

char maze[MAX_ROWS][MAX_COLS];
int robot_row[NUM_ROBOTS];
int robot_col[NUM_ROBOTS];
int robot_dir[NUM_ROBOTS];
int robot_speed[NUM_ROBOTS];

void init_maze() {
    int row, col;
    for (row = 0; row < MAX_ROWS; row++) {
        for (col = 0; col < MAX_COLS; col++) {
            maze[row][col] = rand() % 2? '.' : '#';
        }
    }
}

void init_robots() {
    int row, col;
    for (int i = 0; i < NUM_ROBOTS; i++) {
        do {
            row = rand() % MAX_ROWS;
            col = rand() % MAX_COLS;
        } while (maze[row][col]!= '.');
        robot_row[i] = row;
        robot_col[i] = col;
        robot_dir[i] = rand() % 4;
        robot_speed[i] = rand() % 5 + 1;
    }
}

void print_maze() {
    int row, col;
    for (row = 0; row < MAX_ROWS; row++) {
        for (col = 0; col < MAX_COLS; col++) {
            printf("%c", maze[row][col]);
        }
        printf("\n");
    }
}

void move_robot(int index) {
    int row = robot_row[index];
    int col = robot_col[index];
    int dir = robot_dir[index];
    int new_row = row;
    int new_col = col;

    switch (dir) {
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

    if (maze[new_row][new_col] == '.') {
        robot_row[index] = new_row;
        robot_col[index] = new_col;
    }
}

int main() {
    srand(time(NULL));
    init_maze();
    init_robots();

    int elapsed_time = 0;
    while (elapsed_time < 1000) {
        system("clear");
        print_maze();
        for (int i = 0; i < NUM_ROBOTS; i++) {
            int row = robot_row[i];
            int col = robot_col[i];
            printf("R%d: (%d,%d) dir:%d speed:%d\n", i + 1, row, col, robot_dir[i], robot_speed[i]);
        }
        for (int i = 0; i < NUM_ROBOTS; i++) {
            move_robot(i);
        }
        usleep(100000); // 100ms
        elapsed_time += 100;
    }

    return 0;
}