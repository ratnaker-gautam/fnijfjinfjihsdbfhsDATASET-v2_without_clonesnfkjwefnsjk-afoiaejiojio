//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// A colorful array of benchmark results
char* results[] = {
    "Swift as a coursing river!",
    "With all the force of a great typhoon!",
    "The sun's rays in all their glory!",
    "A bolt of lightning from the blue!",
    "Faster than a speeding bullet!",
    "An eagle soaring through the sky!",
    "A cheetah chasing its prey!",
    "A hummingbird's wings in flight!",
    "A comet streaking through the stars!",
    "A meteor shower illuminating the night!"
};

// Our benchmarking function, ready to race!
void benchmark(void (*func)(void), int iterations) {
    // Mark the starting line
    clock_t start = clock();

    // Run the function multiple times like a marathon
    for (int i = 0; i < iterations; i++) {
        func();
    }

    // Stop the stopwatch and calculate the time elapsed
    clock_t end = clock();
    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;

    // Announce the results with a cheerful fanfare
    printf("Benchmark complete! Time elapsed: %.3f seconds\n", elapsed);
    printf("Performance: %s\n", results[rand() % (sizeof(results) / sizeof(char*))]);
}

// A simple yet speedy function to test our benchmark
void hello_world() {
    printf("Hello, world!\n");
}

// The main event where the races begin!
int main() {
    // Set up the race parameters
    int iterations = 1000000;

    // Announce the upcoming race with a smile
    printf("Benchmarking the 'hello_world' function with %d iterations.\n", iterations);

    // Start the race!
    benchmark(hello_world, iterations);

    // Congratulate the winner and cheer on the participants
    printf("Congratulations to 'hello_world' for a stellar performance!\n");
    printf("May all your future races be just as swift and cheerful.\n");

    return 0;
}