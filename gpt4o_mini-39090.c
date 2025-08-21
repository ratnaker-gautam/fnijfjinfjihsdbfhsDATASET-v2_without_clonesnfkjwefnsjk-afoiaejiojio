//GPT-4o-mini DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define FIB_LIMIT 20

// Structure to hold Fibonacci data
typedef struct {
    int index;
    unsigned long long value;
} FibData;

// Function to calculate Fibonacci numbers
void* calculate_fibonacci(void* arg) {
    FibData* data = (FibData*)arg;

    if (data->index == 0) {
        data->value = 0;
    } else if (data->index == 1) {
        data->value = 1;
    } else {
        FibData lower1 = {data->index - 1, 0};
        FibData lower2 = {data->index - 2, 0};

        pthread_t thread1, thread2;

        // Calculate lower Fibonacci numbers in parallel
        pthread_create(&thread1, NULL, calculate_fibonacci, &lower1);
        pthread_create(&thread2, NULL, calculate_fibonacci, &lower2);

        pthread_join(thread1, NULL);
        pthread_join(thread2, NULL);

        data->value = lower1.value + lower2.value;
    }

    pthread_exit(NULL);
}

// Function to visualize the Fibonacci sequence
void visualize_fibonacci(unsigned long long* Fibonacci) {
    printf("\nFibonacci Sequence Visualization:\n");
    for (int i = 0; i < FIB_LIMIT; i++) {
        printf("%llu ", Fibonacci[i]);
    }
    printf("\n\nGraphical Representation:\n");
    for (int i = 0; i < FIB_LIMIT; i++) {
        printf("Index %2d: ", i);
        int stars = Fibonacci[i] / 100; // Simple scaling for visualization
        for (int j = 0; j < stars && j < 50; j++) {
            printf("*");
        }
        printf("\n");
    }
}

int main() {
    unsigned long long Fibonacci[FIB_LIMIT];
    pthread_t threads[FIB_LIMIT];
    FibData data[FIB_LIMIT];

    // Create threads to compute Fibonacci
    for (int i = 0; i < FIB_LIMIT; i++) {
        data[i].index = i;
        pthread_create(&threads[i], NULL, calculate_fibonacci, &data[i]);
    }

    // Join threads and store results
    for (int i = 0; i < FIB_LIMIT; i++) {
        pthread_join(threads[i], NULL);
        Fibonacci[i] = data[i].value;
    }

    // Visualize the Fibonacci sequence
    visualize_fibonacci(Fibonacci);

    return 0;
}