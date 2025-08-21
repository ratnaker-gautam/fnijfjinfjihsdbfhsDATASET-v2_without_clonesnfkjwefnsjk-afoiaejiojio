//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20

int maze[SIZE][SIZE];
int start_x, start_y, end_x, end_y;

void generate_maze() {
    int x, y, count = 0;

    for (x = 0; x < SIZE; x++) {
        for (y = 0; y < SIZE; y++) {
            maze[x][y] = 1;
        }
    }

    srand(time(NULL));

    start_x = rand() % SIZE;
    start_y = rand() % SIZE;
    maze[start_x][start_y] = 0;

    end_x = rand() % SIZE;
    end_y = rand() % SIZE;
    maze[end_x][end_y] = 0;

    while (count < 5) {
        x = rand() % SIZE;
        y = rand() % SIZE;

        if (maze[x][y] == 1) {
            maze[x][y] = 0;
            count++;
        }
    }
}

void print_maze() {
    int x, y;

    for (x = 0; x < SIZE; x++) {
        for (y = 0; y < SIZE; y++) {
            if (maze[x][y] == 1) {
                printf("#");
            } else if (maze[x][y] == 0) {
                printf(" ");
            } else {
                printf("S");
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