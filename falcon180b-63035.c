//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_THREADS 100

int grid[MAX_ROWS][MAX_COLS];
int start_row, start_col, end_row, end_col;
int num_threads;

void init_grid() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            grid[i][j] = -1;
        }
    }
}

void *pathfinding_thread(void *arg) {
    int id = *(int *) arg;
    int row = start_row + id * (end_row - start_row) / num_threads;
    int col = start_col + id * (end_col - start_col) / num_threads;

    while (row < end_row && col < end_col) {
        if (grid[row][col] == -1) {
            grid[row][col] = id;
            row++;
            col++;
        } else {
            break;
        }
    }
}

int main() {
    init_grid();
    srand(time(NULL));
    start_row = rand() % MAX_ROWS;
    start_col = rand() % MAX_COLS;
    end_row = rand() % MAX_ROWS;
    end_col = rand() % MAX_COLS;

    num_threads = 4;
    pthread_t threads[num_threads];

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, pathfinding_thread, (void *) &i);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = start_row; i < end_row; i++) {
        for (int j = start_col; j < end_col; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}