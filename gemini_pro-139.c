//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: unmistakable
// **Benchmarking Whirlwind**
//  Captain: Code Maverick

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Jetpack Precision Timing
#define NANOSEC_PER_SEC 1000000000

// Supersonic Array
int *arr;

// Black Hole Size
#define ARRAY_SIZE 1000000

// Mission Control
int main() {

    // Pre-Flight Diagnostics
    struct timespec start, end;
    double elapsed;

    // Warp Speed Allocation
    arr = malloc(ARRAY_SIZE * sizeof(int));
    if (arr == NULL) {
        fprintf(stderr, "Memory failure! Abort mission!\n");
        return 1;
    }

    // Engine Ignition
    // Mission 1: Sequential Ascent
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = i;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);

    // Telemetry
    elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / NANOSEC_PER_SEC;
    printf("Mission 1: %.3f seconds\n", elapsed);

    // Mission 2: Parallel Ascent
    clock_gettime(CLOCK_MONOTONIC, &start);
    #pragma omp parallel for
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = i;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);

    // Telemetry
    elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / NANOSEC_PER_SEC;
    printf("Mission 2: %.3f seconds\n", elapsed);

    // Mission 3: Lunar Landing
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int i = ARRAY_SIZE - 1; i >= 0; i--) {
        arr[i] = i;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);

    // Telemetry
    elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / NANOSEC_PER_SEC;
    printf("Mission 3: %.3f seconds\n", elapsed);

    // Mission 4: Parallel Lunar Landing
    clock_gettime(CLOCK_MONOTONIC, &start);
    #pragma omp parallel for
    for (int i = ARRAY_SIZE - 1; i >= 0; i--) {
        arr[i] = i;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);

    // Telemetry
    elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / NANOSEC_PER_SEC;
    printf("Mission 4: %.3f seconds\n", elapsed);

    // Mission Complete: Touchdown
    free(arr);
    printf("\nAll missions successful. Prepare for re-entry.\n");

    return 0;
}