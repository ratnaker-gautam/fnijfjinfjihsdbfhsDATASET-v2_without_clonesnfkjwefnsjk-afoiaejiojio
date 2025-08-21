//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define MAX_THREADS 10

typedef struct {
    int id;
    void (*fn)(void *arg);
    void *arg;
} thread_t;

thread_t threads[MAX_THREADS];
int thread_count = 0;

void thread_create(void (*fn)(void *arg), void *arg) {
    if (thread_count >= MAX_THREADS) {
        printf("Error: Maximum number of threads reached\n");
        return;
    }

    threads[thread_count].id = thread_count;
    threads[thread_count].fn = fn;
    threads[thread_count].arg = arg;

    thread_count++;
}

void thread_join(int id) {
    for (int i = 0; i < thread_count; i++) {
        if (threads[i].id == id) {
            threads[i].fn(threads[i].arg);
            thread_count--;
            break;
        }
    }
}

void fibonacci(int n, int *result) {
    if (n <= 1) {
        *result = n;
        return;
    }

    int a = 0, b = 1, c;

    for (int i = 2; i <= n; i++) {
        c = a + b;
        a = b;
        b = c;
    }

    *result = b;
}

void print_fibonacci(int n) {
    int result;
    char buffer[32];

    fibonacci(n, &result);

    snprintf(buffer, sizeof(buffer), "Fibonacci %d = %d\n", n, result);
    printf("%s", buffer);
}

int main() {
    for (int i = 0; i < 10; i++) {
        thread_create(print_fibonacci, (void *)i);
    }

    for (int i = 0; i < 10; i++) {
        thread_join(i);
    }

    return 0;
}