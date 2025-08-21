//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: ephemeral
#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Constants
#define MAX_NUMBER 1000000
#define SEGMENT_SIZE 10000

// Type definitions
typedef struct {
    bool *numbers;
    int size;
} Segment;

// Function prototypes
Segment *create_segment(int size);
void delete_segment(Segment *segment);
void mark_non_primes(Segment *segment);
int count_primes(Segment *segment);

// Main function
int main() {
    // Start the timer
    clock_t start = clock();

    // Create the first segment
    Segment *segment = create_segment(SEGMENT_SIZE);

    // Mark non-primes in the segment
    mark_non_primes(segment);

    // Initialize the total prime count
    int total_primes = 0;

    // Count the number of primes consecutively for 100 times
    for (int i = 0; i < 100; i++) {
        int number = SEGMENT_SIZE * i + 3;
        int count = count_primes(segment);

        printf("%d %d\n", number, count);

        total_primes += count;

        delete_segment(segment);
        segment = create_segment(SEGMENT_SIZE);
        mark_non_primes(segment);
    }

    // Print the total number of primes
    printf("Total primes: %d\n", total_primes);

    // Stop the timer
    clock_t end = clock();

    // Print the elapsed time
    double elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Elapsed time: %.3f seconds\n", elapsed_time);

    return 0;
}

// Function definitions
Segment *create_segment(int size) {
    Segment *segment = malloc(sizeof(Segment));
    segment->size = size;
    segment->numbers = calloc(size, sizeof(bool));
    return segment;
}

void delete_segment(Segment *segment) {
    free(segment->numbers);
    free(segment);
}

void mark_non_primes(Segment *segment) {
    for (int i = 0; i < segment->size; i++) {
        int number = i + 3;
        if (number % 2 == 0) {
            segment->numbers[i] = true;
            continue;
        }
        for (int j = 3; j <= sqrt(number); j += 2) {
            if (number % j == 0) {
                segment->numbers[i] = true;
                break;
            }
        }
    }
}

int count_primes(Segment *segment) {
    int count = 0;
    for (int i = 0; i < segment->size; i++) {
        int number = i + 3;
        if (!segment->numbers[i]) {
            count++;
        }
    }
    return count;
}