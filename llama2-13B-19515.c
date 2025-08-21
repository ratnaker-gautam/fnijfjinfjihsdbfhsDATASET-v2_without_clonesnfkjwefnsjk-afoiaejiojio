//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAZE_ROWS 10
#define MAZE_COLS 10
#define TARGET_VALUE 5

typedef struct {
    int row;
    int col;
} coord_t;

typedef struct {
    coord_t start;
    coord_t end;
    coord_t target;
    int visited[MAZE_ROWS][MAZE_COLS];
} maze_t;

void init_maze(maze_t* m) {
    int i, j;
    for (i = 0; i < MAZE_ROWS; i++) {
        for (j = 0; j < MAZE_COLS; j++) {
            m->visited[i][j] = 0;
            if (i == 0 || i == MAZE_ROWS - 1 || j == 0 || j == MAZE_COLS - 1) {
                m->visited[i][j] = 1; // walls
            } else if (rand() % 10 < 5) {
                m->visited[i][j] = 1; // random walls
            }
        }
    }
    m->start = (coord_t){0, 0};
    m->end = (coord_t){MAZE_ROWS - 1, MAZE_COLS - 1};
    m->target = (coord_t){rand() % MAZE_ROWS, rand() % MAZE_COLS};
}

void print_maze(maze_t* m) {
    int i, j;
    for (i = 0; i < MAZE_ROWS; i++) {
        for (j = 0; j < MAZE_COLS; j++) {
            if (m->visited[i][j]) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

coord_t find_target(maze_t* m) {
    coord_t current = m->start;
    while (current.row != m->target.row || current.col != m->target.col) {
        if (current.row == m->end.row && current.col == m->end.col) {
            break; // found the end!
        }
        int next_row = current.row + (rand() % 2 - 1);
        int next_col = current.col + (rand() % 2 - 1);
        if (next_row < 0 || next_row >= MAZE_ROWS || next_col < 0 || next_col >= MAZE_COLS) {
            continue; // wall!
        }
        if (m->visited[next_row][next_col]) {
            continue; // already visited!
        }
        m->visited[next_row][next_col] = 1;
        current = (coord_t){next_row, next_col};
    }
    return current;
}

int main() {
    maze_t m;
    init_maze(&m);
    print_maze(&m);
    coord_t target = find_target(&m);
    printf("Target found at (%d, %d)\n", target.row, target.col);
    return 0;
}