//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: peaceful
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20

typedef struct {
    int x, y;
} point;

bool maze[HEIGHT][WIDTH];

void generate_maze() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = true;
        }
    }

    int x = 0, y = 0;
    point stack[WIDTH * HEIGHT];
    int top = 0;

    while (top > 0 || !maze[y][x]) {
        if (!maze[y][x]) {
            maze[y][x] = true;
            stack[top++] = (point) {x, y};
            int dirs[4] = {0, 1, 2, 3};
            for (int i = 0; i < 4; i++) {
                int j = rand() % 4;
                int tmp = dirs[i];
                dirs[i] = dirs[j];
                dirs[j] = tmp;
            }
            for (int i = 0; i < 4; i++) {
                switch (dirs[i]) {
                    case 0:
                        if (y > 0 && maze[y - 1][x]) {
                            y--;
                            break;
                        }
                    case 1:
                        if (x < WIDTH - 1 && maze[y][x + 1]) {
                            x++;
                            break;
                        }
                    case 2:
                        if (y < HEIGHT - 1 && maze[y + 1][x]) {
                            y++;
                            break;
                        }
                    case 3:
                        if (x > 0 && maze[y][x - 1]) {
                            x--;
                            break;
                        }
                }
            }
        } else {
            top--;
            x = stack[top].x;
            y = stack[top].y;
        }
    }
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j] ? '#' : ' ');
        }
        printf("\n");
    }
}

int main() {
    generate_maze();
    print_maze();
    return 0;
}