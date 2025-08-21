//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Structure to hold the arguments for the Fibonacci calculation
typedef struct {
    int n;      // The Fibonacci number to calculate
    int index;  // The index for output positioning
} fibargs;

// The recursive function to calculate Fibonacci numbers
void* fibonacci(void* args) {
    fibargs* fargs = (fibargs*) args;
    int n = fargs->n;
    int index = fargs->index;

    if (n < 0) {
        printf("Fibonacci of negative index is not defined.\n");
        return NULL;
    }
    
    // Simple base cases
    if (n == 0) {
        printf("Fibonacci[%d]: 0\n", index);
        return NULL;
    }
    if (n == 1) {
        printf("Fibonacci[%d]: 1\n", index);
        return NULL;
    }

    // Prepare arguments for the next two Fibonacci numbers
    fibargs* args1 = malloc(sizeof(fibargs));
    fibargs* args2 = malloc(sizeof(fibargs));

    args1->n = n - 1;
    args1->index = index + 1;

    args2->n = n - 2;
    args2->index = index + 2;

    pthread_t thread1, thread2;

    // Create threads for the two recursive calls
    pthread_create(&thread1, NULL, fibonacci, args1);
    pthread_create(&thread2, NULL, fibonacci, args2);

    // Wait for both threads to complete
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    // Free allocated memory for the arguments
    free(args1);
    free(args2);

    return NULL;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <n>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int n = atoi(argv[1]);
    
    printf("Calculating Fibonacci numbers asynchronously up to: %d\n", n);
    
    // Prepare the arguments for the main Fibonacci call
    fibargs args;
    args.n = n;
    args.index = 0;

    // Start the asynchronous Fibonacci calculation
    pthread_t main_thread;
    pthread_create(&main_thread, NULL, fibonacci, &args);

    // Wait for the main thread to finish
    pthread_join(main_thread, NULL);

    printf("Completed calculating Fibonacci numbers up to: %d\n", n);

    return 0;
}