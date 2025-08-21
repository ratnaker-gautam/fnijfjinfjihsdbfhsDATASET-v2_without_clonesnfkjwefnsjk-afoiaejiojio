//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <limits.h>

#define MAX_N 1000000
#define MAX_THREADS 8

typedef struct {
    int start;
    int end;
} thread_data;

void *runner(void *param) {
    int id = *(int *) param;
    thread_data *data = (thread_data *) malloc(sizeof(thread_data));
    data->start = id * (MAX_N / MAX_THREADS);
    data->end = (id == MAX_THREADS - 1)? MAX_N - 1 : (id + 1) * (MAX_N / MAX_THREADS) - 1;

    int count = 0;
    for (int i = data->start; i <= data->end; i++) {
        if (isPrime(i)) {
            count++;
        }
    }

    pthread_exit((void *) count);
}

int isPrime(int n) {
    if (n <= 1) {
        return 0;
    }

    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            return 0;
        }
    }

    return 1;
}

int main(int argc, char *argv[]) {
    pthread_t threads[MAX_THREADS];
    int counts[MAX_THREADS];
    int total_count = 0;

    srand(time(NULL));

    for (int i = 0; i < MAX_THREADS; i++) {
        int *param = malloc(sizeof(int));
        *(int *) param = i;
        pthread_create(&threads[i], NULL, runner, param);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], (void **) &counts[i]);
        total_count += *(int *) counts[i];
        free(counts[i]);
    }

    printf("Total prime numbers found: %d\n", total_count);

    return 0;
}