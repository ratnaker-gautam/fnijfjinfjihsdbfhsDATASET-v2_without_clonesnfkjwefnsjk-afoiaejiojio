//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROWS 5
#define COLUMNS 5

char maze[ROWS][COLUMNS] = {
    { 'S', 'X', ' ', ' ', ' ' },
    { ' ', 'X', ' ', 'X', ' ' },
    { ' ', ' ', ' ', ' ', ' ' },
    { ' ', 'X', ' ', 'X', ' ' },
    { ' ', ' ', ' ', ' ', 'E' }
};

bool visited[ROWS][COLUMNS];

void print_maze() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

bool is_valid_move(int row, int column) {
    return (row >= 0 && row < ROWS && column >= 0 && column < COLUMNS && maze[row][column] != 'X' && !visited[row][column]);
}

bool find_path(int row, int column) {
    if (row == ROWS - 1 && column == COLUMNS - 1) {
        return true;
    }

    visited[row][column] = true;

    if (is_valid_move(row, column + 1)) {
        if (find_path(row, column + 1)) {
            return true;
        }
    }

    if (is_valid_move(row + 1, column)) {
        if (find_path(row + 1, column)) {
            return true;
        }
    }

    if (is_valid_move(row, column - 1)) {
        if (find_path(row, column - 1)) {
            return true;
        }
    }

    if (is_valid_move(row - 1, column)) {
        if (find_path(row - 1, column)) {
            return true;
        }
    }

    visited[row][column] = false;

    return false;
}

int main() {
    print_maze();

    if (find_path(0, 0)) {
        printf("Path found!\n");
    } else {
        printf("No path found.\n");
    }

    return 0;
}