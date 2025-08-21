//GEMINI-pro DATASET v1.0 Category: Binary Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

typedef struct {
    int start;
    int end;
    int *arr;
    int *result;
} thread_args;

void *convert_binary(void *args) {
    thread_args *arg = (thread_args *)args;

    for (int i = arg->start; i < arg->end; i++) {
        int num = arg->arr[i];
        int binary[32];
        int j = 0;

        while (num > 0) {
            binary[j++] = num % 2;
            num /= 2;
        }

        arg->result[i] = 0;
        for (int k = 0; k < j; k++) {
            arg->result[i] += binary[k] * (1 << k);
        }
    }

    pthread_exit(NULL);
}

int main() {
    int arr[] = {12, 34, 56, 78, 90, 102, 114, 126, 138, 150};
    int result[10];

    pthread_t threads[NUM_THREADS];
    thread_args args[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        args[i].start = i * (10 / NUM_THREADS);
        args[i].end = (i + 1) * (10 / NUM_THREADS);
        args[i].arr = arr;
        args[i].result = result;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, convert_binary, &args[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < 10; i++) {
        printf("%d -> %d\n", arr[i], result[i]);
    }

    return 0;
}