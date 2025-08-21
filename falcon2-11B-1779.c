//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Function to generate a maze
void generate_maze(int maze[100][100], int width, int height) {
    int start[2], end[2];
    srand(time(0)); // Initialize random number generator

    // Set start and end points
    start[0] = rand() % width;
    start[1] = rand() % height;
    end[0] = rand() % width;
    end[1] = rand() % height;

    // Generate maze using recursive backtracking algorithm
    generate_maze_recursive(maze, start, end, width, height);
}

// Recursive function to generate a maze
void generate_maze_recursive(int maze[100][100], int start[2], int end[2], int width, int height) {
    if (start[0] == end[0] && start[1] == end[1]) {
        // Path found, mark the path
        for (int i = start[0]; i <= end[0]; i++) {
            for (int j = start[1]; j <= end[1]; j++) {
                maze[i][j] = '*';
            }
        }
        return;
    }

    // Explore all possible directions
    int dirs[8][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
    for (int i = 0; i < 8; i++) {
        int new_x = start[0] + dirs[i][0];
        int new_y = start[1] + dirs[i][1];

        // Check if new position is within the maze and not visited before
        if (new_x >= 0 && new_x < width && new_y >= 0 && new_y < height && maze[new_x][new_y] == '0') {
            // Mark the current position as visited and recursively explore the next position
            maze[new_x][new_y] = '*';
            generate_maze_recursive(maze, start, end, width, height);

            // Backtrack by marking the current position as unvisited
            maze[new_x][new_y] = '0';
        }
    }
}

// Function to print the maze
void print_maze(int maze[100][100], int width, int height) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%c", maze[j][i]);
        }
        printf("\n");
    }
}

int main() {
    int maze[100][100] = {0};
    int width = 10;
    int height = 10;
    generate_maze(maze, width, height);
    print_maze(maze, width, height);
    return 0;
}