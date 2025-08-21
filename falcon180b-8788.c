//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 4
#define STACK_SIZE (1024 * 1024)

int fib_stack[STACK_SIZE];
int top = 0;

void push(int value) {
    if (top >= STACK_SIZE - 1) {
        printf("Stack overflow\n");
        exit(EXIT_FAILURE);
    }
    fib_stack[++top] = value;
}

int pop() {
    if (top <= 0) {
        printf("Stack underflow\n");
        exit(EXIT_FAILURE);
    }
    return fib_stack[top--];
}

void *fibonacci(void *arg) {
    int id = *(int *) arg;
    int a = 0, b = 1, c;

    for (int i = 0; i < 10; i++) {
        c = a + b;
        push(c);
        a = b;
        b = c;
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS] = {0, 1, 2, 3};

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, fibonacci, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    while (top > 0) {
        printf("%d ", pop());
    }

    return 0;
}