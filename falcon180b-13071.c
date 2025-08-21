//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25
#define CHAR_SET_SIZE 95

enum {
    EMPTY = 0,
    WALL = 1,
    PATH = 2
};

typedef struct {
    int x;
    int y;
} Point;

void generate_maze(char maze[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            maze[i][j] = WALL;
        }
    }
    maze[0][0] = PATH;
    Point current = {0, 0};
    Point next = {0, 0};
    int directions[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
    srand(time(NULL));
    while (current.y < HEIGHT - 1 && current.x < WIDTH - 1) {
        int direction = rand() % 4;
        next.x = current.x + directions[direction][0];
        next.y = current.y + directions[direction][1];
        if (next.x >= 0 && next.x < WIDTH && next.y >= 0 && next.y < HEIGHT && maze[next.y][next.x] == WALL) {
            maze[current.y][current.x] |= (1 << direction);
            maze[next.y][next.x] |= (1 << (direction + 2));
            current = next;
        } else {
            int k;
            for (k = 0; k < 4; ++k) {
                if (k!= direction && k!= (direction + 2)) {
                    Point p = {current.x + directions[k][0], current.y + directions[k][1]};
                    if (p.x >= 0 && p.x < WIDTH && p.y >= 0 && p.y < HEIGHT && maze[p.y][p.x] == WALL) {
                        current = p;
                        break;
                    }
                }
            }
        }
    }
}

void print_maze(char maze[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            if (maze[i][j] == WALL) {
                printf("#");
            } else if (maze[i][j] == PATH) {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    char maze[HEIGHT][WIDTH];
    generate_maze(maze);
    print_maze(maze);
    return 0;
}