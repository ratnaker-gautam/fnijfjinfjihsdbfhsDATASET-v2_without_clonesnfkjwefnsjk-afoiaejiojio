//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: secure
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define WIDTH 21
#define HEIGHT 11

int maze[HEIGHT][WIDTH];
int start_x, start_y;
int end_x, end_y;

void create_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = 1;
        }
    }

    start_x = rand() % HEIGHT;
    start_y = rand() % WIDTH;
    maze[start_x][start_y] = 0;

    end_x = rand() % HEIGHT;
    end_y = rand() % WIDTH;
    maze[end_x][end_y] = 2;
}

void print_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else if (maze[i][j] == 2) {
                printf("E");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    create_maze();
    print_maze();

    return 0;
}