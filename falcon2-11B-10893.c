//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_X 50
#define MAX_Y 50

int maze[MAX_X][MAX_Y];
int width, height;

void generate_maze() {
    srand(time(0));

    int i, j;
    for (i = 0; i < width; i++) {
        for (j = 0; j < height; j++) {
            maze[i][j] = 0;
        }
    }

    int start_x, start_y;
    for (i = 0; i < width; i++) {
        for (j = 0; j < height; j++) {
            if (maze[i][j] == 0) {
                start_x = i;
                start_y = j;
                break;
            }
        }
        if (start_x!= 0) {
            break;
        }
    }

    int num_walls = 0;
    int num_tries = 0;
    while (num_tries < 100000) {
        int x = rand() % width;
        int y = rand() % height;

        if (maze[x][y] == 0) {
            maze[x][y] = 1;
            num_walls++;
            if (x == start_x && y == start_y) {
                num_tries = 100000;
            }
        } else if (maze[x][y] == 1) {
            maze[x][y] = 0;
        }
    }
}

int main() {
    width = MAX_X;
    height = MAX_Y;

    printf("Generating maze...\n");
    generate_maze();

    printf("Maze width: %d\n", width);
    printf("Maze height: %d\n", height);

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%d ", maze[j][i]);
        }
        printf("\n");
    }

    return 0;
}