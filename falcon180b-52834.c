//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

typedef struct {
    int start;
    int end;
} range;

void *runner(void *args) {
    int thread_id = *(int *) args;
    range *ranges = (range *) malloc(MAX_THREADS * sizeof(range));
    int i, j;

    for (i = 0; i < MAX_THREADS; i++) {
        ranges[i].start = MAX_SIZE / MAX_THREADS * i;
        ranges[i].end = MAX_SIZE / MAX_THREADS * (i + 1);
    }

    for (i = ranges[thread_id].start; i < ranges[thread_id].end; i++) {
        for (j = 2; j <= sqrt(i); j++) {
            if (i % j == 0) {
                break;
            }
        }
        if (j > sqrt(i)) {
            printf("%d is a prime number\n", i);
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int i;

    srand(time(NULL));

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, (void *) &i);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}