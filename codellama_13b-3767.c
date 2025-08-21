//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_SIZE 10
#define WALL_CHAR '#'
#define PATH_CHAR ' '

void generate_maze(char maze[MAZE_SIZE][MAZE_SIZE]) {
    int i, j, k, row, col, start_row, start_col, end_row, end_col;
    int visited[MAZE_SIZE][MAZE_SIZE];

    // Initialize the maze with walls
    for (i = 0; i < MAZE_SIZE; i++) {
        for (j = 0; j < MAZE_SIZE; j++) {
            maze[i][j] = WALL_CHAR;
        }
    }

    // Randomly select the starting and ending points
    srand(time(NULL));
    start_row = rand() % MAZE_SIZE;
    start_col = rand() % MAZE_SIZE;
    end_row = rand() % MAZE_SIZE;
    end_col = rand() % MAZE_SIZE;

    // Mark the starting point as visited
    visited[start_row][start_col] = 1;

    // Generate the maze
    for (k = 0; k < MAZE_SIZE * MAZE_SIZE; k++) {
        // Randomly select a cell
        row = rand() % MAZE_SIZE;
        col = rand() % MAZE_SIZE;

        // If the cell is not visited, mark it as visited and check if it is the ending point
        if (visited[row][col] == 0) {
            visited[row][col] = 1;
            if (row == end_row && col == end_col) {
                break;
            }
        }

        // If the cell is visited, randomly select a neighboring cell that is not visited
        else {
            int neighbor_row = row + (rand() % 3 - 1);
            int neighbor_col = col + (rand() % 3 - 1);
            if (neighbor_row >= 0 && neighbor_row < MAZE_SIZE && neighbor_col >= 0 && neighbor_col < MAZE_SIZE && visited[neighbor_row][neighbor_col] == 0) {
                row = neighbor_row;
                col = neighbor_col;
            }
        }

        // If the selected cell is not the starting point, mark it as a path
        if (row != start_row || col != start_col) {
            maze[row][col] = PATH_CHAR;
        }
    }
}

int main() {
    char maze[MAZE_SIZE][MAZE_SIZE];
    generate_maze(maze);
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
    return 0;
}