//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: cheerful
// A shining beacon of benchmarking bliss!

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// The star of our show, a function to be benchmarked
int sumOfDigits(int n) {
    int sum = 0;
    while (n > 0) {
        sum += n % 10;
        n /= 10;
    }
    return sum;
}

// A playful benchmark function, like a merry-go-round of measurements
void benchmark(int (*func)(int), int n) {
    clock_t start, end;
    double elapsedTime;
    int i;

    printf("\nNow measuring the whimsical '%s' function:\n", func);

    // Warm up the code, like a pre-show warm-up act
    for (i = 0; i < 10000; i++) {
        (*func)(i);
    }

    // Time to shine! Measuring the performance
    start = clock();
    for (i = 0; i < n; i++) {
        (*func)(i);
    }
    end = clock();

    elapsedTime = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Ta-da! It took %.3f seconds to add up digits of %d numbers.\n", elapsedTime, n);
}

int main() {
    int n = 1000000;  // A grand number for our performance test

    printf("Welcome to the Benchmarking Extravaganza!\n");

    // Let's put our star function to the test
    benchmark(sumOfDigits, n);

    return 0;
}