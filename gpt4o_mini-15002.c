//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int number;
    long long result;
} ThreadData;

void* factorial(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    if (data->number == 0 || data->number == 1) {
        data->result = 1; // Base case
        return NULL;
    }

    // Prepare data for the recursive call
    ThreadData* new_data = (ThreadData*)malloc(sizeof(ThreadData));
    new_data->number = data->number - 1;

    pthread_t thread;
    pthread_create(&thread, NULL, factorial, new_data); // Create new thread for n-1

    pthread_join(thread, NULL); // Wait for the thread to finish

    // Calculate the result
    data->result = data->number * new_data->result;
    free(new_data); // Free allocated memory

    return NULL;
}

int main() {
    int n;
    printf("Enter a number to calculate its factorial: ");
    scanf("%d", &n);

    if (n < 0) {
        printf("Factorial is not defined for negative numbers.\n");
        return -1;
    }

    ThreadData* initial_data = (ThreadData*)malloc(sizeof(ThreadData));
    initial_data->number = n;

    pthread_t initial_thread;
    pthread_create(&initial_thread, NULL, factorial, initial_data); // Create the main thread for n

    pthread_join(initial_thread, NULL); // Wait for the main thread to finish

    printf("Factorial of %d is %lld\n", n, initial_data->result);
    free(initial_data); // Free allocated memory
    return 0;
}