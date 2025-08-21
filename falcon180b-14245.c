//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10

void *runner(void *param);

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_id[NUM_THREADS];
    int i;

    for (i = 0; i < NUM_THREADS; i++) {
        thread_id[i] = i;
        pthread_create(&threads[i], NULL, runner, &thread_id[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

void *runner(void *param) {
    int *thread_id = param;
    int i;

    for (i = 0; i < 10; i++) {
        printf("Thread %d is running...\n", *thread_id);
        fflush(stdout);

        // Example bitwise operations
        int a = 0b11001100;
        int b = 0b00110011;

        // Bitwise AND
        int c = a & b;
        printf("Bitwise AND: %d\n", c);

        // Bitwise OR
        int d = a | b;
        printf("Bitwise OR: %d\n", d);

        // Bitwise XOR
        int e = a ^ b;
        printf("Bitwise XOR: %d\n", e);

        // Bitwise NOT
        int f = ~a;
        printf("Bitwise NOT: %d\n", f);

        // Left shift
        int g = a << 2;
        printf("Left shift by 2: %d\n", g);

        // Right shift
        int h = a >> 2;
        printf("Right shift by 2: %d\n", h);

        // Bitwise complement
        int i = ~a;
        printf("Bitwise complement: %d\n", i);

        // Bitwise AND with a mask
        int j = a & 0b11110000;
        printf("Bitwise AND with a mask: %d\n", j);

        // Bitwise OR with a mask
        int k = a | 0b00001111;
        printf("Bitwise OR with a mask: %d\n", k);
    }

    return NULL;
}