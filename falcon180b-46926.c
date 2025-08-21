//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_ROWS 9
#define MAX_COLS 9
#define MAX_THREADS 9
#define MAX_NUMBERS 10

int grid[MAX_ROWS][MAX_COLS];
int solution[MAX_ROWS][MAX_COLS];
int num_threads;
pthread_t threads[MAX_THREADS];
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *sudoku_solver(void *arg) {
    int row = *(int *) arg;
    int col = 0;

    while (col < MAX_COLS) {
        pthread_mutex_lock(&lock);
        int num = 1;

        while (num <= MAX_NUMBERS && (row + col / MAX_COLS) % 3!= (col % 3)) {
            int r = row / MAX_ROWS;
            int c = col / MAX_COLS;

            if (grid[r][c] == num) {
                pthread_mutex_unlock(&lock);
                return NULL;
            }

            if (grid[r][c] == 0) {
                grid[r][c] = num;
                solution[r][c] = num;
                pthread_mutex_unlock(&lock);
                return (void *) 1;
            }

            num++;
        }

        col++;
        pthread_mutex_unlock(&lock);
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            grid[i][j] = 0;
        }
    }

    num_threads = 0;

    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (grid[i][j] == 0) {
                pthread_create(&threads[num_threads], NULL, sudoku_solver, (void *) &i);
                num_threads++;
            }
        }
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%d ", solution[i][j]);
        }
        printf("\n");
    }

    return 0;
}