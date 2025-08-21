//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define NUM_RUNS 10
#define MAX_INT 1000000

// Function to simulate the gathering of resources in the wasteland
void gather_resources(int *resources, int size) {
    for (int i = 0; i < size; i++) {
        resources[i] = rand() % MAX_INT; // Randomly generate resource quantities
    }
}

// Function to simulate the processing of resources
void process_resources(int *resources, int size) {
    for (int i = 0; i < size; i++) {
        resources[i] *= 2; // Double the resources as a form of processing
    }
}

// Benchmarking function to measure elapsed time
double benchmark(void (*func)(int *, int), int *resources, int size) {
    clock_t start_time = clock();
    func(resources, size);
    clock_t end_time = clock();
    return ((double)(end_time - start_time)) / CLOCKS_PER_SEC; // Return elapsed time in seconds
}

// Main function - the heart of the survivor's quest
int main() {
    int size = 1000000; // Size of resources array
    int *resources = (int *)malloc(size * sizeof(int));
    
    if (resources == NULL) {
        fprintf(stderr, "Error: Memory allocation failed!\n");
        return EXIT_FAILURE;
    }

    // Environment status
    printf("In a world ravaged by chaos, survivors strive to gather and process limited resources...\n");
    sleep(2); // Simulate a pause to set the apocalyptic scene

    double total_gather_time = 0, total_process_time = 0;

    // Running the benchmark multiple times to average the performance
    for (int i = 0; i < NUM_RUNS; i++) {
        printf("\nCycle %d: Gathering resources...\n", i + 1);
        double gather_time = benchmark(gather_resources, resources, size);
        total_gather_time += gather_time;
        printf("Resources gathered in %.6f seconds.\n", gather_time);

        printf("Cycle %d: Processing gathered resources...\n", i + 1);
        double process_time = benchmark(process_resources, resources, size);
        total_process_time += process_time;
        printf("Resources processed in %.6f seconds.\n", process_time);
    }

    // Average times
    printf("\nTotal runs: %d\n", NUM_RUNS);
    printf("Average gather time: %.6f seconds.\n", total_gather_time / NUM_RUNS);
    printf("Average process time: %.6f seconds.\n", total_process_time / NUM_RUNS);

    // Free the allocated memory
    free(resources);
    printf("The burden of survival diminishes as resources are managed wisely.\n");
    
    return EXIT_SUCCESS;
}