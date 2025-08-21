//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

void print_maze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

void generate_maze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
}

void print_solution(char maze[ROWS][COLS], int solution[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (solution[i][j]) {
                printf("* ");
            } else {
                printf("%c ", maze[i][j]);
            }
        }
        printf("\n");
    }
}

void solve_maze(char maze[ROWS][COLS], int solution[ROWS][COLS]) {
    int start_row = 0, start_col = 0;
    while (maze[start_row][start_col] == '#') {
        start_row = rand() % ROWS;
        start_col = rand() % COLS;
    }
    solution[start_row][start_col] = 1;

    int dirs[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int next_row, next_col;
    while (1) {
        int dir = rand() % 4;
        next_row = start_row + dirs[dir][0];
        next_col = start_col + dirs[dir][1];

        if (next_row >= 0 && next_row < ROWS && next_col >= 0 && next_col < COLS && maze[next_row][next_col] == '.') {
            solution[next_row][next_col] = 1;
            start_row = next_row;
            start_col = next_col;
        } else {
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];
    generate_maze(maze);

    int solution[ROWS][COLS];
    solve_maze(maze, solution);

    print_maze(maze);
    printf("\n");
    print_solution(maze, solution);

    return 0;
}