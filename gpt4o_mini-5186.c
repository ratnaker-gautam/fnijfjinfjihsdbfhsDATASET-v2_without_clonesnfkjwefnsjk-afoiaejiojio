//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int number;
    long long result;
} FactorialArgs;

void* factorial(void* args) {
    FactorialArgs* factorialArgs = (FactorialArgs*)args;
    int n = factorialArgs->number;

    if (n == 0 || n == 1) {
        factorialArgs->result = 1;  // Base case
    } else {
        pthread_t threads[2];
        FactorialArgs leftArg = { n - 1, 0 };
        FactorialArgs rightArg = { n, 1 }; // The product will be updated after the recursion

        pthread_create(&threads[0], NULL, factorial, (void*)&leftArg);
        pthread_create(&threads[1], NULL, factorial, (void*)&rightArg);

        pthread_join(threads[0], NULL);
        pthread_join(threads[1], NULL);

        factorialArgs->result = leftArg.result * rightArg.result;  // Combine results from left and right threads
    }

    return NULL;
}

int main() {
    int number;
    printf("Enter a non-negative integer to calculate its factorial: ");
    scanf("%d", &number);

    if (number < 0) {
        fprintf(stderr, "Error: Factorial of negative numbers is undefined.\n");
        return -1;
    }

    FactorialArgs args = { number, 0 };
    pthread_t mainThread;

    pthread_create(&mainThread, NULL, factorial, (void*)&args);
    pthread_join(mainThread, NULL);

    printf("Factorial of %d is %lld\n", number, args.result);
    return 0;
}