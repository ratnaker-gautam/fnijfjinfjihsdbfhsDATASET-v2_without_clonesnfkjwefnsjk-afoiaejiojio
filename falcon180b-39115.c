//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

void generate_maze(char maze[ROWS][COLS]);
void print_maze(const char maze[ROWS][COLS]);
int valid_move(int x, int y, char maze[ROWS][COLS]);
void solve_maze(char maze[ROWS][COLS], int start_x, int start_y);

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];
    generate_maze(maze);
    print_maze(maze);

    int start_x, start_y;
    do {
        printf("Enter starting position (row, col): ");
        scanf("%d %d", &start_x, &start_y);
    } while (!valid_move(start_x, start_y, maze));

    solve_maze(maze, start_x, start_y);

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

int valid_move(int x, int y, char maze[ROWS][COLS]) {
    if (x >= 0 && x < ROWS && y >= 0 && y < COLS && maze[x][y] == '.') {
        return 1;
    }
    return 0;
}

void solve_maze(char maze[ROWS][COLS], int start_x, int start_y) {
    int end_x = start_x, end_y = start_y;

    while (end_x!= COLS - 1 || end_y!= ROWS - 1) {
        int dx, dy;
        if (end_x < COLS - 1 && maze[end_x + 1][end_y] == '.') {
            dx = 1;
        } else if (end_x > 0 && maze[end_x - 1][end_y] == '.') {
            dx = -1;
        } else if (end_y < ROWS - 1 && maze[end_x][end_y + 1] == '.') {
            dy = 1;
        } else if (end_y > 0 && maze[end_x][end_y - 1] == '.') {
            dy = -1;
        } else {
            return;
        }

        maze[end_x][end_y] = '.';
        end_x += dx;
        end_y += dy;
    }

    printf("Solution:\n");
    print_maze(maze);
}