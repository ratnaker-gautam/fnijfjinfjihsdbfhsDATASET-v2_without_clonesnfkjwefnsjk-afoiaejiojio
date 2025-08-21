//Code Llama-13B DATASET v1.0 Category: Maze Route Finder ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 10
#define M 10
#define PATH_LEN 100

typedef struct {
    int x;
    int y;
} Coord;

void printMaze(char maze[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

void printPath(char maze[N][M], Coord start, Coord end) {
    char path[PATH_LEN];
    int pathLen = 0;
    Coord current = start;

    while (current.x != end.x || current.y != end.y) {
        path[pathLen++] = maze[current.x][current.y];
        if (maze[current.x][current.y] == ' ') {
            current.x++;
        } else if (maze[current.x][current.y] == '|') {
            current.y++;
        } else if (maze[current.x][current.y] == '-') {
            current.x--;
        } else if (maze[current.x][current.y] == '|') {
            current.y--;
        }
    }
    path[pathLen] = '\0';
    printf("Path: %s\n", path);
}

int main() {
    char maze[N][M] = {
        {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-'},
        {'|', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '|'},
        {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-'},
        {'|', ' ', ' ', '|', ' ', '|', ' ', ' ', ' ', '|'},
        {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-'},
        {'|', ' ', '|', ' ', ' ', ' ', ' ', '|', ' ', '|'},
        {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-'},
        {'|', ' ', '|', ' ', '|', ' ', ' ', ' ', ' ', '|'},
        {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-'},
        {'|', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '|'},
        {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-'}
    };

    Coord start = {3, 3};
    Coord end = {9, 9};

    printMaze(maze);
    printPath(maze, start, end);

    return 0;
}