//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20
#define VISITED 0
#define UNVISITED 1
#define RIGHT 1
#define LEFT -1
#define UP -1
#define DOWN 1

int maze[HEIGHT][WIDTH];
int start_x, start_y;
int end_x, end_y;
int dx[4] = {0, RIGHT, LEFT, 0};
int dy[4] = {0, UP, DOWN, 0};

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == VISITED) {
                printf("*");
            } else if (maze[i][j] == UNVISITED) {
                printf(".");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

void generate_maze() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = UNVISITED;
        }
    }

    start_x = rand() % (WIDTH - 1) + 1;
    start_y = rand() % (HEIGHT - 1) + 1;
    end_x = rand() % (WIDTH - 1) + 1;
    end_y = rand() % (HEIGHT - 1) + 1;

    maze[start_y][start_x] = VISITED;

    for (int i = 0; i < 1000; i++) {
        int x = start_x;
        int y = start_y;

        while (maze[y][x]!= UNVISITED) {
            int random_direction = rand() % 4;

            switch (random_direction) {
                case 0:
                    x = (x + dx[0]) % WIDTH;
                    break;
                case 1:
                    y = (y + dy[0]) % HEIGHT;
                    break;
                case 2:
                    x = (x + dx[1]) % WIDTH;
                    break;
                case 3:
                    y = (y + dy[1]) % HEIGHT;
                    break;
            }
        }

        maze[y][x] = VISITED;

        if (maze[y][x] == end_x && maze[y][x] == end_y) {
            break;
        }
    }

    maze[end_y][end_x] = VISITED;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == VISITED) {
                printf("#");
            } else {
                printf(".");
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