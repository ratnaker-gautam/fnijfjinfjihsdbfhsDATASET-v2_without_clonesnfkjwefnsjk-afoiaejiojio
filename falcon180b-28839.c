//Falcon-180B DATASET v1.0 Category: Data mining ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000

typedef struct {
    int row;
    int col;
    int value;
} Cell;

Cell data[MAX_ROWS][MAX_COLS];

void *mine_data(void *param) {
    int row = *(int *) param;
    int sum = 0;
    int count = 0;

    for (int i = 0; i < MAX_COLS; i++) {
        sum += data[row][i].value;
        count++;
    }

    printf("Thread %d mined row %d with sum %d and count %d\n", pthread_self(), row, sum, count);

    return NULL;
}

int main() {
    int i, j;

    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            data[i][j].row = i;
            data[i][j].col = j;
            data[i][j].value = i * j;
        }
    }

    int num_threads = 4;
    pthread_t threads[num_threads];

    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, mine_data, (void *) &i);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}