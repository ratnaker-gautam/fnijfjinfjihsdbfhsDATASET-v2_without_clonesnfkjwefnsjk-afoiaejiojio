//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    unsigned long long int value;
    struct timeval start, end;
} fib_t;

void fibonacci(int n, fib_t *fib);

int main(int argc, char **argv) {
    fib_t fib_num;
    int n;

    if (argc < 2) {
        printf("Usage: %s <number of Fibonacci sequence to calculate>\n", argv[0]);
        return EXIT_FAILURE;
    }

    n = atoi(argv[1]);
    fibonacci(n, &fib_num);

    printf("Fibonacci number %d is: %llu\n", n, fib_num.value);
    printf("Time taken to calculate Fibonacci number %d: %lu us\n", n, (unsigned long) (fib_num.end.tv_sec * 1000000 + fib_num.end.tv_usec - (unsigned long) (fib_num.start.tv_sec * 1000000 + fib_num.start.tv_usec)));

    return EXIT_SUCCESS;
}

void fibonacci(int n, fib_t *fib) {
    fib_t fib_prev, fib_current;

    if (n <= 1) {
        fib->value = n;
        gettimeofday(&fib->start, NULL);
        return;
    }

    fib_prev.value = 0;
    fib_current.value = 1;

    fibonacci(n - 1, &fib_prev);
    fib_current.value += fib_prev.value;

    gettimeofday(&fib_current.start, NULL);
    fib->value = fib_current.value;

    fibonacci(n - 1, &fib_current);

    gettimeofday(&fib->end, NULL);
}