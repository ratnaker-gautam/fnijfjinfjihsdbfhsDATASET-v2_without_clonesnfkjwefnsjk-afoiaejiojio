//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: ephemeral
// procedurally generated maze example program

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    int x;
    int y;
    int visited;
} Cell;

Cell maze[WIDTH][HEIGHT];

void generate_maze(void) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            maze[i][j].x = i;
            maze[i][j].y = j;
            maze[i][j].visited = 0;
        }
    }

    srand(time(NULL));
    int start_x = rand() % WIDTH;
    int start_y = rand() % HEIGHT;
    maze[start_x][start_y].visited = 1;

    while (1) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (maze[x][y].visited == 0) {
            maze[x][y].visited = 1;
            break;
        }
    }

    while (1) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (maze[x][y].visited == 0) {
            maze[x][y].visited = 1;
            break;
        }
    }
}

void print_maze(void) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (maze[i][j].visited == 1) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main(void) {
    generate_maze();
    print_maze();
    return 0;
}