//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 10
#define COL 10

// Function to generate a random maze
void generate_maze(char maze[ROW][COL]) {
    int x, y;
    for (x = 0; x < ROW; x++) {
        for (y = 0; y < COL; y++) {
            maze[x][y] = rand() % 2? '.' : '#';
        }
    }
}

// Function to solve the maze using DFS
void dfs(char maze[ROW][COL], int x, int y) {
    int dx[] = {0, 0, -1, 1};
    int dy[] = {-1, 1, 0, 0};
    int k;

    maze[x][y] = 'S';
    for (k = 0; k < 4; k++) {
        int nx = x + dx[k];
        int ny = y + dy[k];
        if (nx >= 0 && nx < ROW && ny >= 0 && ny < COL && maze[nx][ny] == '#') {
            maze[nx][ny] = '.';
            dfs(maze, nx, ny);
        }
    }
}

// Function to print the maze
void print_maze(char maze[ROW][COL]) {
    int x, y;
    for (x = 0; x < ROW; x++) {
        for (y = 0; y < COL; y++) {
            printf("%c ", maze[x][y]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char maze[ROW][COL];
    generate_maze(maze);
    dfs(maze, 0, 0);
    print_maze(maze);
    return 0;
}