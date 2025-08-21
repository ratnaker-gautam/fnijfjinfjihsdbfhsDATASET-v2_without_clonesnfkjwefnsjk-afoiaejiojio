//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point start;
    Point end;
} Line;

void generate_maze(char maze[10][10], int size) {
    srand(time(NULL));
    int count = 0;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (count % 2 == 0) {
                maze[i][j] = '#';
            } else {
                maze[i][j] = '.';
            }
            count++;
        }
    }
}

void generate_map(char map[10][10], int size, char maze[10][10]) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (maze[i][j] == '#') {
                map[i][j] = 'X';
            } else {
                map[i][j] = '.';
            }
        }
    }
}

void print_map(char map[10][10], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%c ", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int size = 10;
    char maze[10][10];
    generate_maze(maze, size);
    char map[10][10];
    generate_map(map, size, maze);
    print_map(map, size);
    return 0;
}