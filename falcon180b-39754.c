//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define MAX_DROPS 10000

int grid[SIZE][SIZE];
int drops = 0;
int percolated = 0;

void init() {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_drop(int x, int y) {
    grid[x][y] = 1;
    drops++;
    if(drops == MAX_DROPS) {
        percolated = 1;
        return;
    }
    int dx[] = {-1, 0, 1, 0};
    int dy[] = {0, 1, 0, -1};
    for(int k=0; k<4; k++) {
        int nx = x + dx[k];
        int ny = y + dy[k];
        if(nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && grid[nx][ny] == 0) {
            grid[nx][ny] = 1;
            drops++;
        }
    }
}

void print_grid() {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            if(grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init();
    int x, y;
    for(int i=0; i<SIZE*SIZE; i++) {
        x = rand() % SIZE;
        y = rand() % SIZE;
        add_drop(x, y);
    }
    print_grid();
    if(percolated) {
        printf("The system has percolated!\n");
    } else {
        printf("The system has not percolated.\n");
    }
    return 0;
}