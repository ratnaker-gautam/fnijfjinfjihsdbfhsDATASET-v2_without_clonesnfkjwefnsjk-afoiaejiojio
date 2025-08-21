//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: shocked
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

typedef struct {
    bool walls[4];
} Cell;

Cell maze[WIDTH][HEIGHT];

void print_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[x][y].walls[0] ? '|' : ' ');
            printf("%c", maze[x][y].walls[1] ? '-' : ' ');
        }
        printf("\n");
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[x][y].walls[2] ? '|' : ' ');
            printf("%c", maze[x][y].walls[3] ? '_' : ' ');
        }
        printf("\n");
    }
}

void generate_maze() {
    srand(time(NULL));

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            for (int i = 0; i < 4; i++) {
                maze[x][y].walls[i] = true;
            }
        }
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (rand() % 2 == 0) {
                maze[x][y].walls[0] = false;
            }
            if (rand() % 2 == 0) {
                maze[x][y].walls[1] = false;
            }
            if (rand() % 2 == 0) {
                maze[x][y].walls[2] = false;
            }
            if (rand() % 2 == 0) {
                maze[x][y].walls[3] = false;
            }
        }
    }
}

int main() {
    generate_maze();
    print_maze();
    return 0;
}