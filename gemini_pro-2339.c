//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

typedef struct {
    int x;
    int y;
} cell;

void generate_maze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = '#';
        }
    }

    srand(time(NULL));
    cell current = { 0, 0 };
    cell stack[ROWS * COLS];
    int top = 0;

    do {
        maze[current.x][current.y] = ' ';
        cell neighbors[4];
        int num_neighbors = 0;

        if (current.x > 0) {
            neighbors[num_neighbors++] = (cell) { current.x - 1, current.y };
        }
        if (current.x < ROWS - 1) {
            neighbors[num_neighbors++] = (cell) { current.x + 1, current.y };
        }
        if (current.y > 0) {
            neighbors[num_neighbors++] = (cell) { current.x, current.y - 1 };
        }
        if (current.y < COLS - 1) {
            neighbors[num_neighbors++] = (cell) { current.x, current.y + 1 };
        }

        if (num_neighbors > 0) {
            int random_index = rand() % num_neighbors;
            cell next = neighbors[random_index];
            stack[top++] = current;
            current = next;
        } else {
            if (top > 0) {
                current = stack[--top];
            } else {
                break;
            }
        }
    } while (top > 0);
}

void print_maze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char maze[ROWS][COLS];
    generate_maze(maze);
    print_maze(maze);
    return 0;
}