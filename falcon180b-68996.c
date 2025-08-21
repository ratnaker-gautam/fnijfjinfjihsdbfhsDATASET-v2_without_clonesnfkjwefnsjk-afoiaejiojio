//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_ROWS 10
#define MAX_COLS 10

int grid[MAX_ROWS][MAX_COLS];

void init_grid() {
    srand(time(NULL));
    for(int i=0; i<MAX_ROWS; i++) {
        for(int j=0; j<MAX_COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid() {
    for(int i=0; i<MAX_ROWS; i++) {
        for(int j=0; j<MAX_COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void *thread_func(void *param) {
    int row = *(int *)param;
    for(int col=0; col<MAX_COLS; col++) {
        grid[row][col] =!grid[row][col];
    }
}

int main() {
    init_grid();
    print_grid();

    pthread_t threads[MAX_THREADS];
    int rows_per_thread = MAX_ROWS / MAX_THREADS;

    for(int i=0; i<MAX_THREADS; i++) {
        int start_row = i * rows_per_thread;
        int end_row = start_row + rows_per_thread - 1;
        if(i == MAX_THREADS - 1) {
            end_row = MAX_ROWS - 1;
        }
        for(int j=0; j<MAX_COLS; j++) {
            pthread_create(&threads[i], NULL, thread_func, &start_row);
        }
    }

    for(int i=0; i<MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    print_grid();

    return 0;
}