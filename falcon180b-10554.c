//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10

int maze[MAX_ROWS][MAX_COLS] = {0};
int start_row, start_col;
int end_row, end_col;

// Function to generate a random maze
void generate_maze() {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            maze[i][j] = rand() % 2;
        }
    }
}

// Function to print the maze
void print_maze() {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (maze[i][j] == 1) {
                printf("X ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

// Function to find the path using DFS algorithm
void dfs(int row, int col) {
    maze[row][col] = 2;
    if (row == end_row && col == end_col) {
        printf("Path found!\n");
        exit(0);
    }
    if (row < 0 || row >= MAX_ROWS || col < 0 || col >= MAX_COLS || maze[row][col] == 1) {
        return;
    }
    if (maze[row][col] == 0) {
        dfs(row - 1, col);
        dfs(row + 1, col);
        dfs(row, col - 1);
        dfs(row, col + 1);
    }
}

// Main function
int main() {
    srand(time(NULL));
    generate_maze();
    print_maze();

    int i, j;
    printf("Enter the starting point (row, col): ");
    scanf("%d %d", &start_row, &start_col);
    printf("Enter the ending point (row, col): ");
    scanf("%d %d", &end_row, &end_col);

    dfs(start_row, start_col);

    return 0;
}