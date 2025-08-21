//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int count = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void display() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y;
    for (int k = 0; k < DROPS; k++) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if (grid[x][y] == 1) {
            grid[x][y] = -1;
            count++;
        }
    }
}

void check_percolation() {
    int x, y;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == -1) {
                x = i;
                y = j;
                while (x < HEIGHT && grid[x][y] == -1) {
                    x++;
                }
                while (y < WIDTH && grid[x][y] == -1) {
                    y++;
                }
                while (x >= 0 && y >= 0 && grid[x][y] == -1) {
                    grid[x][y] = 0;
                    x--;
                    y--;
                }
            }
        }
    }
}

int main() {
    init();
    display();
    percolate();
    check_percolation();
    display();
    printf("Percolation occurred after %d drops.\n", count);
    return 0;
}