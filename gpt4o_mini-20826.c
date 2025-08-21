//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int number;
    unsigned long long result;
} FactorialArgs;

void* calculate_factorial(void* args) {
    FactorialArgs* factorial_args = (FactorialArgs*)args;
    int n = factorial_args->number;

    if (n == 0 || n == 1) {
        factorial_args->result = 1;
    } else {
        FactorialArgs next_args;
        next_args.number = n - 1;
        pthread_t thread;

        // Creating a thread for the recursive call
        pthread_create(&thread, NULL, calculate_factorial, &next_args);
        pthread_join(thread, NULL); // Wait for the thread to finish

        factorial_args->result = n * next_args.result; // Calculate factorial
    }
    
    return NULL;
}

unsigned long long factorial(int number) {
    FactorialArgs args;
    args.number = number;
    args.result = 0;

    pthread_t thread;
    pthread_create(&thread, NULL, calculate_factorial, &args);
    pthread_join(thread, NULL); // Wait for thread to complete

    return args.result;
}

int main() {
    int number = 0;

    printf("Enter a number to calculate its factorial: ");
    scanf("%d", &number);

    if (number < 0) {
        printf("Factorial of a negative number doesn't exist.\n");
    } else {
        unsigned long long result = factorial(number);
        printf("Factorial of %d is %llu\n", number, result);
    }

    return 0;
}