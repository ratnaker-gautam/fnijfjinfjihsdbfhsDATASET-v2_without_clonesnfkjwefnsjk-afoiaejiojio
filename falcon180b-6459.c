//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_ROWS 50
#define MAX_COLS 50

// Structure for passing data to threads
struct v {
    int id;
    int rows;
    int cols;
};

void *runner(void *param); // The thread

int main() {
    pthread_t workers[MAX_THREADS];
    int i, j, count = 0;
    struct v data[MAX_THREADS];

    // Initialize random seed
    srand(time(0));

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i + 1;
        data[i].rows = rand() % MAX_ROWS + 1;
        data[i].cols = rand() % MAX_COLS + 1;
        pthread_create(&workers[i], NULL, runner, &data[i]);
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(workers[i], NULL);
    }

    return 0;
}

void *runner(void *param) {
    struct v *data = param;
    int i, j, n = data->rows * data->cols;
    char ch = 'A';

    for (i = 0; i < data->rows; i++) {
        for (j = 0; j < data->cols; j++) {
            printf("%c ", ch);
            ch++;
            if (ch > 'Z') {
                ch = 'A';
            }
        }
        printf("\n");
    }

    pthread_exit(0);
}