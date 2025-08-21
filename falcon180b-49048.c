//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define WALL "#"
#define PATH " "
#define START "S"
#define END "E"
#define VISITED "V"

void generate_maze(char maze[SIZE][SIZE]);
void print_maze(const char maze[SIZE][SIZE]);
int is_valid_move(int x, int y, const char maze[SIZE][SIZE]);
void dfs(int x, int y, char maze[SIZE][SIZE]);

int main() {
    srand(time(NULL));
    char maze[SIZE][SIZE];
    generate_maze(maze);
    print_maze(maze);
    dfs(0, 0, maze);
    return 0;
}

void generate_maze(char maze[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            maze[i][j] = WALL;
        }
    }
    maze[0][0] = START;
    maze[SIZE - 1][SIZE - 1] = END;
}

void print_maze(const char maze[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(int x, int y, const char maze[SIZE][SIZE]) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return 0;
    }
    if (maze[x][y] == WALL) {
        return 0;
    }
    return 1;
}

void dfs(int x, int y, char maze[SIZE][SIZE]) {
    maze[x][y] = VISITED;
    int dx[] = {0, 0, 1, -1};
    int dy[] = {1, -1, 0, 0};
    for (int i = 0; i < 4; ++i) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        if (is_valid_move(nx, ny, maze)) {
            dfs(nx, ny, maze);
        }
    }
}