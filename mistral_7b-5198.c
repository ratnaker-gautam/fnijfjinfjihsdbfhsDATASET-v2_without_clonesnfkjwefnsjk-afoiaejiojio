//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FIB 45

typedef struct {
    unsigned long long int a;
    unsigned long long int b;
} fib_t;

void fib(fib_t *fib_num, int n) {
    if (n <= 1) {
        fib_num->a = n;
    } else {
        fib_t fib_prev;
        fib_prev.a = 0;
        fib_prev.b = 1;

        int i;
        for (i = 0; i < n; i++) {
            fib_t fib_next;
            fib_next.a = fib_prev.a + fib_prev.b;
            fib_next.b = fib_prev.b;
            fib_prev = fib_next;
        }

        fib_num->a = fib_prev.a;
        fib_num->b = fib_prev.b;
    }
}

unsigned long long int timer_start() {
    struct timespec start;
    clock_gettime(CLOCK_MONOTONIC, &start);
    return start.tv_sec * 1000000000ULL + start.tv_nsec;
}

void timer_print(unsigned long long int start) {
    struct timespec current;
    clock_gettime(CLOCK_MONOTONIC, &current);
    unsigned long long int elapsed = current.tv_sec * 1000000000ULL + current.tv_nsec;
    elapsed -= start;

    printf("Elapsed time: %llu ns\n", elapsed);
}

int main(void) {
    fib_t fib_num;
    unsigned long long int start;

    fib(&fib_num, MAX_FIB);

    start = timer_start();

    printf("Fibonacci number %d: %llu\n", MAX_FIB, fib_num.a);

    timer_print(start);

    return EXIT_SUCCESS;
}