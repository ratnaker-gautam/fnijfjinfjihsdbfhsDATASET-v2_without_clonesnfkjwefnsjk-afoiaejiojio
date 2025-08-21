//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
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
    int direction = 0;

    while (x != WIDTH - 1 || y != HEIGHT - 1) {
        // Choose a random direction to move in.
        direction = rand() % 4;

        // Move in the chosen direction.
        switch (direction) {
            case 0: // North
                if (y > 0 && maze[y - 1][x] == 1) {
                    y--;
                    maze[y][x] = 0;
                }
                break;
            case 1: // East
                if (x < WIDTH - 1 && maze[y][x + 1] == 1) {
                    x++;
                    maze[y][x] = 0;
                }
                break;
            case 2: // South
                if (y < HEIGHT - 1 && maze[y + 1][x] == 1) {
                    y++;
                    maze[y][x] = 0;
                }
                break;
            case 3: // West
                if (x > 0 && maze[y][x - 1] == 1) {
                    x--;
                    maze[y][x] = 0;
                }
                break;
        }
    }
}

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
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