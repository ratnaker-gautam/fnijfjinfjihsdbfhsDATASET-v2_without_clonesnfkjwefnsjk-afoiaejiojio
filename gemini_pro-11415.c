//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    srand(time(NULL));

    int grid[WIDTH][HEIGHT];
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            grid[x][y] = rand() % 2;
        }
    }

    while (1) {
        for (int x = 0; x < WIDTH; x++) {
            for (int y = 0; y < HEIGHT; y++) {
                int count = 0;
                for (int dx = -1; dx <= 1; dx++) {
                    for (int dy = -1; dy <= 1; dy++) {
                        if (dx == 0 && dy == 0) {
                            continue;
                        }
                        int nx = x + dx;
                        int ny = y + dy;
                        if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) {
                            continue;
                        }
                        count += grid[nx][ny];
                    }
                }
                if (grid[x][y] == 1) {
                    if (count < 2 || count > 3) {
                        grid[x][y] = 0;
                    }
                } else if (count == 3) {
                    grid[x][y] = 1;
                }
            }
        }

        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                printf("%c", grid[x][y] ? '#' : ' ');
            }
            printf("\n");
        }

        usleep(100000);
    }

    return 0;
}