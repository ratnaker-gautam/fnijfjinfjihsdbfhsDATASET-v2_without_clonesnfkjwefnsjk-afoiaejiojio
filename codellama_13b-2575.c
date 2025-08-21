//Code Llama-13B DATASET v1.0 Category: Performance-Critical Component ; Style: invasive
// Performance-Critical Component example program in an invasive style

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void perform_critical_operation(int *data);
void perform_non_critical_operation(int *data);

// Critical component function
void perform_critical_operation(int *data) {
    // Perform critical operation
    for (int i = 0; i < 10000000; i++) {
        data[i] += 1;
    }
}

// Non-critical component function
void perform_non_critical_operation(int *data) {
    // Perform non-critical operation
    for (int i = 0; i < 10000000; i++) {
        data[i] += 2;
    }
}

int main() {
    // Declare variables
    int data[10000000];
    clock_t start, end;

    // Initialize data array
    for (int i = 0; i < 10000000; i++) {
        data[i] = 0;
    }

    // Measure performance of critical component
    start = clock();
    perform_critical_operation(data);
    end = clock();
    printf("Time taken for critical component: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    // Measure performance of non-critical component
    start = clock();
    perform_non_critical_operation(data);
    end = clock();
    printf("Time taken for non-critical component: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    // Output results
    for (int i = 0; i < 10; i++) {
        printf("%d\n", data[i]);
    }

    return 0;
}