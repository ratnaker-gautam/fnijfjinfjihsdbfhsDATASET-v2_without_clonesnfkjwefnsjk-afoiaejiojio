//Code Llama-13B DATASET v1.0 Category: Pathfinding algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_STEPS 100

int main() {
    srand(time(NULL));

    int maze[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2;
        }
    }

    int start_x = rand() % WIDTH;
    int start_y = rand() % HEIGHT;
    int end_x = rand() % WIDTH;
    int end_y = rand() % HEIGHT;

    int steps = 0;
    int x = start_x;
    int y = start_y;

    while (x != end_x || y != end_y) {
        int direction = rand() % 4;
        switch (direction) {
            case 0:
                if (y > 0 && maze[y - 1][x] == 0) {
                    y--;
                }
                break;
            case 1:
                if (y < HEIGHT - 1 && maze[y + 1][x] == 0) {
                    y++;
                }
                break;
            case 2:
                if (x > 0 && maze[y][x - 1] == 0) {
                    x--;
                }
                break;
            case 3:
                if (x < WIDTH - 1 && maze[y][x + 1] == 0) {
                    x++;
                }
                break;
        }
        steps++;
    }

    printf("Solution found in %d steps\n", steps);

    return 0;
}