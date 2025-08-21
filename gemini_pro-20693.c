//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 25

int maze[HEIGHT][WIDTH];

void generate_maze() {
    int x, y;
    for (x = 0; x < WIDTH; x++) {
        for (y = 0; y < HEIGHT; y++) {
            maze[y][x] = 1;
        }
    }

    int visited[HEIGHT][WIDTH];
    for (x = 0; x < WIDTH; x++) {
        for (y = 0; y < HEIGHT; y++) {
            visited[y][x] = 0;
        }
    }

    srand(time(NULL));
    x = rand() % WIDTH;
    y = rand() % HEIGHT;
    visited[y][x] = 1;

    while (1) {
        int directions[4];
        int num_directions = 0;
        if (x > 0 && !visited[y][x - 1]) {
            directions[num_directions++] = 0;  // left
        }
        if (x < WIDTH - 1 && !visited[y][x + 1]) {
            directions[num_directions++] = 1;  // right
        }
        if (y > 0 && !visited[y - 1][x]) {
            directions[num_directions++] = 2;  // up
        }
        if (y < HEIGHT - 1 && !visited[y + 1][x]) {
            directions[num_directions++] = 3;  // down
        }

        if (num_directions == 0) {
            break;
        }

        int direction = directions[rand() % num_directions];
        switch (direction) {
            case 0:  // left
                maze[y][x - 1] = 0;
                x--;
                break;
            case 1:  // right
                maze[y][x + 1] = 0;
                x++;
                break;
            case 2:  // up
                maze[y - 1][x] = 0;
                y--;
                break;
            case 3:  // down
                maze[y + 1][x] = 0;
                y++;
                break;
        }

        visited[y][x] = 1;
    }
}

void print_maze() {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            if (maze[y][x]) {
                printf("#");
            } else {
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