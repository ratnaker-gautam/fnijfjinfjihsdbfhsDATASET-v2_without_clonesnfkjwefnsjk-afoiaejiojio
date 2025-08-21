//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int num;
    long long result;
} FactorialArgs;

void *factorial(void *args) {
    FactorialArgs *fArgs = (FactorialArgs *)args;
    int num = fArgs->num;

    if (num == 0 || num == 1) {
        fArgs->result = 1;
        return NULL;
    }

    pthread_t thread;
    long long left_result = 0;
    long long right_result = 0;

    // Prepare arguments for the left half of the factorial computation
    FactorialArgs *leftArgs = malloc(sizeof(FactorialArgs));
    leftArgs->num = num - 1;

    // Create thread for the recursive call
    pthread_create(&thread, NULL, factorial, leftArgs);
    
    // Calculate the current number
    fArgs->result = num;

    // Wait for the thread to complete and get the result
    pthread_join(thread, NULL);
    
    // Multiply the results
    fArgs->result *= leftArgs->result;
    free(leftArgs);

    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <number>\n", argv[0]);
        return 1;
    }

    int number = atoi(argv[1]);
    if (number < 0) {
        printf("Please enter a non-negative integer.\n");
        return 1;
    }

    pthread_t main_thread;
    FactorialArgs *factorialArgs = malloc(sizeof(FactorialArgs));
    
    factorialArgs->num = number;
    factorialArgs->result = 0;

    // Start the factorial calculation in a separate thread
    pthread_create(&main_thread, NULL, factorial, factorialArgs);
    pthread_join(main_thread, NULL);
    
    printf("Factorial of %d is: %lld\n", number, factorialArgs->result);
    free(factorialArgs);

    return 0;
}