//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20

char maze[WIDTH][HEIGHT];
int visited[WIDTH][HEIGHT];

void generateMaze() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j] = '#';
            visited[i][j] = 0;
        }
    }

    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    visited[x][y] = 1;

    while (1) {
        int directions[4] = {0, 1, 2, 3};

        for (int i = 0; i < 4; i++) {
            int index = rand() % 4;

            int dx = 0;
            int dy = 0;

            switch (directions[index]) {
                case 0:
                    dx = -1;
                    break;
                case 1:
                    dy = 1;
                    break;
                case 2:
                    dx = 1;
                    break;
                case 3:
                    dy = -1;
                    break;
            }

            int nx = x + dx;
            int ny = y + dy;

            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && !visited[nx][ny]) {
                maze[x][y] = ' ';
                maze[nx][ny] = ' ';

                visited[nx][ny] = 1;

                x = nx;
                y = ny;

                break;
            }
        }

        int count = 0;

        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                if (visited[i][j]) {
                    count++;
                }
            }
        }

        if (count == WIDTH * HEIGHT) {
            break;
        }
    }
}

void printMaze() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", maze[i][j]);
        }

        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    generateMaze();
    printMaze();

    return 0;
}