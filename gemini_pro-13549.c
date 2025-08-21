//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: ephemeral
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

int maze[WIDTH][HEIGHT];
int visited[WIDTH][HEIGHT];

void generate_maze() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j] = 1;
            visited[i][j] = 0;
        }
    }

    srand(time(NULL));

    int i = rand() % WIDTH;
    int j = rand() % HEIGHT;

    visited[i][j] = 1;

    while (1) {
        int directions[4] = {0, 1, 2, 3};

        for (int k = 0; k < 4; k++) {
            int index = rand() % 4;
            int temp = directions[index];
            directions[index] = directions[k];
            directions[k] = temp;
        }

        for (int k = 0; k < 4; k++) {
            int direction = directions[k];

            int ni = i;
            int nj = j;

            switch (direction) {
                case 0:
                    ni--;
                    break;
                case 1:
                    nj++;
                    break;
                case 2:
                    ni++;
                    break;
                case 3:
                    nj--;
                    break;
            }

            if (ni >= 0 && ni < WIDTH && nj >= 0 && nj < HEIGHT && !visited[ni][nj]) {
                maze[i][j] &= ~(1 << direction);
                maze[ni][nj] &= ~(1 << (direction + 2) % 4);

                visited[ni][nj] = 1;

                i = ni;
                j = nj;

                break;
            }
        }

        int count = 0;

        for (int k = 0; k < WIDTH; k++) {
            for (int l = 0; l < HEIGHT; l++) {
                if (!visited[k][l]) {
                    count++;
                }
            }
        }

        if (count == 0) {
            break;
        }
    }
}

void print_maze() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (maze[i][j] & 1) {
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