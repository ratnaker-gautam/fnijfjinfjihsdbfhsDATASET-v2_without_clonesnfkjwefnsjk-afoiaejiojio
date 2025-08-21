//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 20
#define DROPS 500

void init(int height, int width, char grid[][width]) {
    for(int i = 0; i < height; i++) {
        for(int j = 0; j < width; j++) {
            grid[i][j] = '.';
        }
    }
}

void draw(int height, int width, char grid[][width]) {
    for(int i = 0; i < height; i++) {
        for(int j = 0; j < width; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

void drop(int height, int width, char grid[][width]) {
    for(int i = 0; i < height; i++) {
        for(int j = 0; j < width; j++) {
            if(grid[i][j] == '.') {
                grid[i][j] = '*';
            }
        }
    }
}

int main() {
    srand(time(NULL));

    int height = HEIGHT;
    int width = WIDTH;
    char grid[height][width];

    init(height, width, grid);

    for(int i = 0; i < DROPS; i++) {
        drop(height, width, grid);
        draw(height, width, grid);
        usleep(50000);
    }

    return 0;
}