//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: complete
#include <stdio.h>
#include <stdlib.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// The maze is represented as a 2D array of integers, where each cell can
// have one of the following values:
//
// 0 - Empty cell
// 1 - Wall
// 2 - Start cell
// 3 - End cell
int maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 1, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 1, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
    {1, 0, 1, 0, 0, 0, 0, 0, 2, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 3, 1}
};

// The following вспомогательные функции are used to solve the maze:
int find_start_cell(int maze[MAZE_HEIGHT][MAZE_WIDTH]);
int is_valid_move(int maze[MAZE_HEIGHT][MAZE_WIDTH], int x, int y);
int solve_maze(int maze[MAZE_HEIGHT][MAZE_WIDTH], int x, int y);
void print_maze(int maze[MAZE_HEIGHT][MAZE_WIDTH]);

int main() {
    // Find the starting cell
    int start_cell = find_start_cell(maze);

    // If the starting cell is not found, the maze is invalid
    if (start_cell == -1) {
        printf("Invalid maze: no starting cell found\n");
        return 1;
    }

    // Solve the maze
    int success = solve_maze(maze, start_cell / MAZE_WIDTH, start_cell % MAZE_WIDTH);

    // If the maze is solved, print the solution
    if (success) {
        printf("Maze solved!\n");
        print_maze(maze);
    } else {
        printf("Maze could not be solved\n");
    }

    return 0;
}

int find_start_cell(int maze[MAZE_HEIGHT][MAZE_WIDTH]) {
    for (int y = 0; y < MAZE_HEIGHT; y++) {
        for (int x = 0; x < MAZE_WIDTH; x++) {
            if (maze[y][x] == 2) {
                return y * MAZE_WIDTH + x;
            }
        }
    }

    return -1;
}

int is_valid_move(int maze[MAZE_HEIGHT][MAZE_WIDTH], int x, int y) {
    return x >= 0 && x < MAZE_WIDTH && y >= 0 && y < MAZE_HEIGHT && maze[y][x] != 1;
}

int solve_maze(int maze[MAZE_HEIGHT][MAZE_WIDTH], int x, int y) {
    // If we have reached the end cell, we have solved the maze
    if (maze[y][x] == 3) {
        return 1;
    }

    // Mark the current cell as visited
    maze[y][x] = 4;

    // Try all possible moves from the current cell
    int success = 0;
    if (is_valid_move(maze, x + 1, y)) {
        success = solve_maze(maze, x + 1, y);
        if (success) {
            return 1;
        }
    }
    if (is_valid_move(maze, x - 1, y)) {
        success = solve_maze(maze, x - 1, y);
        if (success) {
            return 1;
        }
    }
    if (is_valid_move(maze, x, y + 1)) {
        success = solve_maze(maze, x, y + 1);
        if (success) {
            return 1;
        }
    }
    if (is_valid_move(maze, x, y - 1)) {
        success = solve_maze(maze, x, y - 1);
        if (success) {
            return 1;
        }
    }

    // If no valid moves were found, backtrack to the previous cell
    maze[y][x] = 0;
    return 0;
}

void print_maze(int maze[MAZE_HEIGHT][MAZE_WIDTH]) {
    for (int y = 0; y < MAZE_HEIGHT; y++) {
        for (int x = 0; x < MAZE_WIDTH; x++) {
            switch (maze[y][x]) {
                case 0:
                    printf(" ");
                    break;
                case 1:
                    printf("#");
                    break;
                case 2:
                    printf("S");
                    break;
                case 3:
                    printf("E");
                    break;
                case 4:
                    printf(".");
                    break;
            }
        }
        printf("\n");
    }
}