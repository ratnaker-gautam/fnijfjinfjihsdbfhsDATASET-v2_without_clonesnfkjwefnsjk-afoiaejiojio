//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 4
#define NUM_OPERATIONS 1000

typedef struct {
    int id;
    int start;
    int end;
} thread_data;

void *runner(void *arg) {
    int i;
    thread_data *data = arg;

    for (i = data->start; i < data->end; i++) {
        int j;
        for (j = 0; j < NUM_OPERATIONS; j++) {
            int k;
            for (k = 0; k < 100; k++) {
                int sum = 0;
                sum += i + j + k;
            }
        }
    }

    return NULL;
}

int main() {
    int i, j;
    thread_data threads[MAX_THREADS];
    pthread_t thread_id[MAX_THREADS];

    srand(time(NULL));

    for (i = 0; i < MAX_THREADS; i++) {
        threads[i].id = i;
        threads[i].start = i * MAX_SIZE / MAX_THREADS;
        threads[i].end = (i + 1) * MAX_SIZE / MAX_THREADS - 1;
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&thread_id[i], NULL, runner, &threads[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}