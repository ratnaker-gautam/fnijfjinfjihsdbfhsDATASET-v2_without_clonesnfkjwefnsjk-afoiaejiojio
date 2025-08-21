//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

void generate_maze(char maze[ROWS][COLS]);
void print_maze(const char maze[ROWS][COLS]);
int check_move(int x, int y, char maze[ROWS][COLS]);
void solve_maze(char maze[ROWS][COLS]);

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];
    generate_maze(maze);
    print_maze(maze);

    solve_maze(maze);

    return 0;
}

void generate_maze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
}

void print_maze(const char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int check_move(int x, int y, char maze[ROWS][COLS]) {
    if (x < 0 || x >= ROWS || y < 0 || y >= COLS)
        return 0;

    if (maze[x][y] == '#')
        return 0;

    return 1;
}

void solve_maze(char maze[ROWS][COLS]) {
    int start_x = 0, start_y = 0;
    int end_x = ROWS - 1, end_y = COLS - 1;

    while (start_x!= end_x || start_y!= end_y) {
        if (check_move(start_x, start_y + 1, maze)) {
            start_y++;
        } else if (check_move(start_x + 1, start_y, maze)) {
            start_x++;
        } else if (check_move(start_x, start_y - 1, maze)) {
            start_y--;
        } else if (check_move(start_x - 1, start_y, maze)) {
            start_x--;
        }
    }

    printf("Solution:\n");
    print_maze(maze);
}