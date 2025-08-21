//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 4

typedef struct {
    int start;
    int end;
} thread_data;

void *runner(void *param) {
    int *data = (int *) param;
    int start = ((thread_data *) data)->start;
    int end = ((thread_data *) data)->end;

    for (int i = start; i < end; i++) {
        data[i] = i * 2;
    }

    return NULL;
}

int main() {
    int data[MAX_SIZE];
    int num_threads = 0;
    pthread_t threads[MAX_THREADS];

    printf("Enter the number of threads (max %d): ", MAX_THREADS);
    scanf("%d", &num_threads);

    if (num_threads > MAX_THREADS || num_threads <= 0) {
        printf("Invalid number of threads.\n");
        return 1;
    }

    int chunk_size = MAX_SIZE / num_threads;
    for (int i = 0; i < num_threads; i++) {
        thread_data *td = (thread_data *) malloc(sizeof(thread_data));
        td->start = i * chunk_size;
        td->end = (i == num_threads - 1)? MAX_SIZE : (i + 1) * chunk_size;
        pthread_create(&threads[i], NULL, runner, td);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Done.\n");
    return 0;
}