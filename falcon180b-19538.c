//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 40
#define DROPS 500
#define MAX_RAIN 5

void init(char grid[HEIGHT][WIDTH])
{
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            grid[i][j] = '.';
        }
    }
}

void draw(char grid[HEIGHT][WIDTH])
{
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int count_rain(char grid[HEIGHT][WIDTH])
{
    int count = 0;
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            if (grid[i][j] >= '0' && grid[i][j] <= '9') {
                ++count;
            }
        }
    }
    return count;
}

void rain(char grid[HEIGHT][WIDTH])
{
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            if (grid[i][j] == '.' && rand() % 10 < 5) {
                grid[i][j] = '0' + rand() % 9;
            } else if (grid[i][j] >= '0' && grid[i][j] <= '9') {
                ++grid[i][j];
                if (grid[i][j] > '9') {
                    grid[i][j] = '.';
                }
            }
        }
    }
}

int main()
{
    srand(time(NULL));
    char grid[HEIGHT][WIDTH];
    init(grid);

    while (1) {
        system("clear");
        draw(grid);
        rain(grid);
        usleep(100000);
    }

    return 0;
}