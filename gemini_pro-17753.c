//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 50
#define HEIGHT 25

int maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];
int stack[HEIGHT * WIDTH][2];
int top = 0;

void generate_maze() {
    int x, y, direction, next_x, next_y;
    srand(time(NULL));

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            maze[y][x] = 1;
            visited[y][x] = 0;
        }
    }

    x = rand() % WIDTH;
    y = rand() % HEIGHT;
    visited[y][x] = 1;
    while (top < HEIGHT * WIDTH) {
        direction = rand() % 4;
        switch (direction) {
            case 0:
                next_x = x - 1;
                next_y = y;
                break;
            case 1:
                next_x = x + 1;
                next_y = y;
                break;
            case 2:
                next_x = x;
                next_y = y - 1;
                break;
            case 3:
                next_x = x;
                next_y = y + 1;
                break;
        }

        if (next_x >= 0 && next_x < WIDTH && next_y >= 0 && next_y < HEIGHT && !visited[next_y][next_x]) {
            maze[y][x] &= ~(1 << direction);
            maze[next_y][next_x] &= ~(1 << ((direction + 2) % 4));
            x = next_x;
            y = next_y;
            visited[y][x] = 1;
            stack[top][0] = x;
            stack[top][1] = y;
            top++;
        } else {
            top--;
            if (top < 0) {
                break;
            }
            x = stack[top][0];
            y = stack[top][1];
        }
    }
}

void print_maze() {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            if (maze[y][x] == 1) {
                printf("#");
            } else if (maze[y][x] == 0) {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    generate_maze();
    print_maze();
    return 0;
}