//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/resource.h>

int main() {
    // Get the current process's memory usage
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);

    // Print the memory usage in a human-readable format
    printf("Memory usage:\n");
    printf("  - Maximum resident set size: %ld kB\n", usage.ru_maxrss);
    printf("  - Integral shared memory size: %ld kB\n", usage.ru_ixrss);
    printf("  - Integral unshared data size: %ld kB\n", usage.ru_idrss);
    printf("  - Integral unshared stack size: %ld kB\n", usage.ru_isrss);

    // Keep track of the previous memory usage so we can calculate the difference
    struct rusage prev_usage;
    memcpy(&prev_usage, &usage, sizeof(usage));

    // Loop forever, printing the memory usage every second
    while (1) {
        // Get the current memory usage
        getrusage(RUSAGE_SELF, &usage);

        // Calculate the difference in memory usage since the last iteration
        struct rusage diff;
        memcpy(&diff, &usage, sizeof(usage));
        diff.ru_maxrss -= prev_usage.ru_maxrss;
        diff.ru_ixrss -= prev_usage.ru_ixrss;
        diff.ru_idrss -= prev_usage.ru_idrss;
        diff.ru_isrss -= prev_usage.ru_isrss;

        // Print the difference in memory usage
        printf("\nMemory usage difference since last iteration:\n");
        printf("  - Maximum resident set size: %ld kB\n", diff.ru_maxrss);
        printf("  - Integral shared memory size: %ld kB\n", diff.ru_ixrss);
        printf("  - Integral unshared data size: %ld kB\n", diff.ru_idrss);
        printf("  - Integral unshared stack size: %ld kB\n", diff.ru_isrss);

        // Update the previous memory usage
        memcpy(&prev_usage, &usage, sizeof(usage));

        // Sleep for one second
        sleep(1);
    }

    return 0;
}