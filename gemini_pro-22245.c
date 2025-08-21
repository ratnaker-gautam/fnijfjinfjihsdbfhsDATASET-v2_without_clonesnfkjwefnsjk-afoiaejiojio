//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 25

int maze[HEIGHT][WIDTH];

void generateMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 1;
        }
    }

    int x = 0;
    int y = 0;

    while (x != WIDTH - 1 || y != HEIGHT - 1) {
        int directions[4];
        int numDirections = 0;

        if (x > 0 && maze[y][x - 1] == 1) {
            directions[numDirections++] = 0;
        }
        if (y > 0 && maze[y - 1][x] == 1) {
            directions[numDirections++] = 1;
        }
        if (x < WIDTH - 1 && maze[y][x + 1] == 1) {
            directions[numDirections++] = 2;
        }
        if (y < HEIGHT - 1 && maze[y + 1][x] == 1) {
            directions[numDirections++] = 3;
        }

        if (numDirections == 0) {
            x = 0;
            y = 0;
        } else {
            int direction = directions[rand() % numDirections];

            switch (direction) {
                case 0:
                    x--;
                    break;
                case 1:
                    y--;
                    break;
                case 2:
                    x++;
                    break;
                case 3:
                    y++;
                    break;
            }

            maze[y][x] = 0;
        }
    }
}

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j] == 1 ? '#' : ' ');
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