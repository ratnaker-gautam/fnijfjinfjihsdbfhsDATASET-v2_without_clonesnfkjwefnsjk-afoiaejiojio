//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int count = 0;

void init_grid() {
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void display_grid() {
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            if(grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y, k;
    for(int i=0; i<DROPS; i++) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if(grid[x][y] == 0) {
            grid[x][y] = 1;
            count++;
        }
    }
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            k = 0;
            if(grid[i][j] == 1) {
                if(i>0 && grid[i-1][j] == 1) k++;
                if(i<HEIGHT-1 && grid[i+1][j] == 1) k++;
                if(j>0 && grid[i][j-1] == 1) k++;
                if(j<WIDTH-1 && grid[i][j+1] == 1) k++;
                if(k < THRESHOLD) {
                    grid[i][j] = 0;
                    count--;
                }
            }
        }
    }
}

int main() {
    srand(time(0));
    init_grid();
    printf("Press Enter to drop water...\n");
    getchar();
    percolate();
    display_grid();
    printf("Total drops: %d\n", DROPS);
    printf("Total percolated drops: %d\n", count);
    return 0;
}