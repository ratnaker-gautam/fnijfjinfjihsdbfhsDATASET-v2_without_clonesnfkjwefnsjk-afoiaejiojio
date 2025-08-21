//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_ROWS 25

typedef struct {
    int id;
    int row;
    int col;
} ThreadData;

void *print_pattern(void *param) {
    ThreadData *data = (ThreadData *) param;
    int id = data->id;
    int row = data->row;
    int col = data->col;

    printf("Thread %d is printing row %d, column %d\n", id, row, col);

    for (int i = 0; i < MAX_ROWS; i++) {
        if (i == row) {
            printf("*");
        } else {
            printf(" ");
        }
    }

    printf("\n");

    pthread_exit(0);
}

int main() {
    pthread_t threads[MAX_THREADS];
    ThreadData data[MAX_THREADS];

    srand(time(NULL));

    for (int i = 0; i < MAX_THREADS; i++) {
        data[i].id = i;
        data[i].row = rand() % MAX_ROWS;
        data[i].col = rand() % MAX_ROWS;

        pthread_create(&threads[i], NULL, print_pattern, &data[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}