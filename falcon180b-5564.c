//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define HEIGHT 10
#define WIDTH 10
#define NUM_THREADS 4

// structure for thread data
typedef struct {
    int id;
    int startRow;
    int endRow;
} ThreadData;

// 2D boolean array to represent the percolation system
char percolationSystem[HEIGHT][WIDTH];

// function prototypes
void initPercolationSystem();
void printPercolationSystem();
int checkForPercolation(int row, int col);
void *runThread(void *arg);

// main function
int main() {
    pthread_t threads[NUM_THREADS];

    // initialize the percolation system
    initPercolationSystem();

    // create threads
    int rowStart = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        ThreadData *data = (ThreadData *) malloc(sizeof(ThreadData));
        data->id = i + 1;
        data->startRow = rowStart;
        data->endRow = rowStart + HEIGHT / NUM_THREADS;
        pthread_create(&threads[i], NULL, runThread, data);
        rowStart += HEIGHT / NUM_THREADS;
    }

    // join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // print the percolation system
    printPercolationSystem();

    return 0;
}

// initialize the percolation system with random open and closed cells
void initPercolationSystem() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            percolationSystem[i][j] = rand() % 2;
        }
    }
}

// print the percolation system
void printPercolationSystem() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (percolationSystem[i][j] == 0) {
                printf(".");
            } else {
                printf("X");
            }
        }
        printf("\n");
    }
}

// check if there is percolation from the top to the bottom
int checkForPercolation(int row, int col) {
    if (row == HEIGHT - 1) {
        return 1;
    } else if (percolationSystem[row][col] == 0) {
        percolationSystem[row][col] = 1;
        int count = 0;
        if (checkForPercolation(row + 1, col) == 1) {
            count++;
        }
        if (checkForPercolation(row + 1, col + 1) == 1) {
            count++;
        }
        if (count > 0) {
            return 1;
        } else {
            percolationSystem[row][col] = 0;
            return 0;
        }
    } else {
        return 0;
    }
}

// run a thread to check a portion of the percolation system
void *runThread(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    for (int i = data->startRow; i < data->endRow; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (checkForPercolation(i, j) == 1) {
                printf("Percolation found by thread %d\n", data->id);
                return NULL;
            }
        }
    }
    return NULL;
}