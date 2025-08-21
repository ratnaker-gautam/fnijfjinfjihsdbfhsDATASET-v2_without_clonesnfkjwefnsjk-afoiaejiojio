//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 50
#define MAX_COLS 50
#define NUM_NEIGHBORS 4
#define NUM_THREADS 4

typedef struct {
    int row;
    int col;
} Cell;

Cell grid[MAX_ROWS][MAX_COLS];

void initGrid() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            grid[i][j].row = -1;
            grid[i][j].col = -1;
        }
    }
}

void percolate(int row, int col) {
    int count = 0;
    for (int i = 0; i < NUM_NEIGHBORS; i++) {
        int r = row + rand() % 2 - 1;
        int c = col + rand() % 2 - 1;
        if (r >= 0 && r < MAX_ROWS && c >= 0 && c < MAX_COLS) {
            if (grid[r][c].row == -1) {
                grid[r][c].row = row;
                grid[r][c].col = col;
                count++;
            }
        }
    }
    if (count == 0) {
        grid[row][col].row = -1;
        grid[row][col].col = -1;
    }
}

void *threadFunc(void *param) {
    int id = (int)param;
    int row = id * (MAX_ROWS / NUM_THREADS) + rand() % (MAX_ROWS / NUM_THREADS);
    int col = rand() % MAX_COLS;
    percolate(row, col);
    return NULL;
}

int main() {
    srand(time(NULL));
    initGrid();
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, threadFunc, (void *)i);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (grid[i][j].row!= -1) {
                printf("%d ", grid[i][j].row + 1);
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
    return 0;
}