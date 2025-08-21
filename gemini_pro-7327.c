//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define ROWS 5
#define COLS 5
#define START 'S'
#define END 'E'
#define WALL '#'
#define PATH '.'

int maze[ROWS][COLS] = {
    {'#', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', '#'},
    {'#', '#', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', '#'},
    {'#', '#', '#', '#', '#'}
};

typedef struct {
    int row;
    int col;
} Location;

Location find_start(void) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (maze[i][j] == START) {
                return (Location) {i, j};
            }
        }
    }

    return (Location) {-1, -1};
}

void print_maze(void) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int valid_move(int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return 0;
    }

    return maze[row][col] != WALL;
}

int solve_maze(Location start) {
    if (!valid_move(start.row, start.col)) {
        return 0;
    }

    if (maze[start.row][start.col] == END) {
        return 1;
    }

    maze[start.row][start.col] = PATH;

    if (solve_maze((Location) {start.row + 1, start.col})) {
        return 1;
    }

    if (solve_maze((Location) {start.row - 1, start.col})) {
        return 1;
    }

    if (solve_maze((Location) {start.row, start.col + 1})) {
        return 1;
    }

    if (solve_maze((Location) {start.row, start.col - 1})) {
        return 1;
    }

    maze[start.row][start.col] = ' ';

    return 0;
}

int main(void) {
    Location start = find_start();
    if (start.row == -1 || start.col == -1) {
        printf("No starting point found in the maze.\n");
        return 1;
    }

    if (solve_maze(start)) {
        printf("Maze solved!\n");
        print_maze();
    } else {
        printf("No solution found for the given maze.\n");
    }

    return 0;
}