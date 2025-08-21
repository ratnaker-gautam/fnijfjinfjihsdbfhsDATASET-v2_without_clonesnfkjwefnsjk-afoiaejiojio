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

    // Reset result
    factorialArgs->result = 1;

    // Recursive factorial calculation
    void recursiveFactorial(int num, long long* res) {
        if (num == 0 || num == 1) {
            *res = 1;
            return;
        }
        long long partial_result = 1;
        recursiveFactorial(num - 1, &partial_result);
        *res = num * partial_result;
    }

    // Start the recursive calculation
    recursiveFactorial(n, &(factorialArgs->result));
    
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <number1> <number2> ... <numberN>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int count = argc - 1;
    pthread_t threads[count];
    FactorialArgs factorialArgs[count];

    // Create threads for each factorial computation
    for (int i = 0; i < count; i++) {
        factorialArgs[i].number = atoi(argv[i + 1]);
        if (pthread_create(&threads[i], NULL, factorial, &factorialArgs[i]) != 0) {
            perror("Failed to create thread");
            return EXIT_FAILURE;
        }
    }

    // Join threads and retrieve results
    for (int i = 0; i < count; i++) {
        pthread_join(threads[i], NULL);
        printf("Factorial of %d is %lld\n", factorialArgs[i].number, factorialArgs[i].result);
    }

    return EXIT_SUCCESS;
}