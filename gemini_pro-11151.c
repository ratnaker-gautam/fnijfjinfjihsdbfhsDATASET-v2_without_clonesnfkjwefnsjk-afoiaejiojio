//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 10

char maze[MAX_SIZE][MAX_SIZE];
int visited[MAX_SIZE][MAX_SIZE];
int path[MAX_SIZE*MAX_SIZE];
int path_len;

void print_maze() {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int find_path(int x, int y) {
    if (x < 0 || x >= MAX_SIZE || y < 0 || y >= MAX_SIZE) {
        return 0;
    }
    if (maze[x][y] == '#' || visited[x][y]) {
        return 0;
    }
    if (x == MAX_SIZE - 1 && y == MAX_SIZE - 1) {
        return 1;
    }

    visited[x][y] = 1;
    path[path_len++] = x * MAX_SIZE + y;

    if (find_path(x + 1, y) || find_path(x - 1, y) || find_path(x, y + 1) || find_path(x, y - 1)) {
        return 1;
    }

    visited[x][y] = 0;
    path_len--;
    return 0;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            maze[i][j] = (rand() % 10 < 3) ? '#' : ' ';
        }
    }

    maze[0][0] = maze[MAX_SIZE - 1][MAX_SIZE - 1] = ' ';

    print_maze();

    if (find_path(0, 0)) {
        printf("Path found:\n");
        for (int i = 0; i < path_len; i++) {
            int x = path[i] / MAX_SIZE;
            int y = path[i] % MAX_SIZE;
            maze[x][y] = '*';
        }
        print_maze();
    } else {
        printf("No path found.\n");
    }

    return 0;
}