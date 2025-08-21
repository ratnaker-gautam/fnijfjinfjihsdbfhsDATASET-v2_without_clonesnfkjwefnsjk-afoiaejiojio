//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: scientific
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/resource.h>

int main() {
    // Define the data structures for the memory usage statistics
    struct rusage usage;

    // Get the initial memory usage statistics
    getrusage(RUSAGE_SELF, &usage);

    // Print the initial memory usage statistics
    printf("Initial memory usage:\n");
    printf("Maximum resident set size: %ld bytes\n", usage.ru_maxrss);
    printf("Integral shared memory size: %ld bytes\n", usage.ru_ixrss);
    printf("Integral unshared data size: %ld bytes\n", usage.ru_idrss);
    printf("Integral unshared stack size: %ld bytes\n", usage.ru_isrss);
    printf("Page reclaims: %ld\n", usage.ru_minflt);
    printf("Page faults: %ld\n", usage.ru_majflt);
    printf("Swaps: %ld\n", usage.ru_nswap);
    printf("Block input operations: %ld\n", usage.ru_inblock);
    printf("Block output operations: %ld\n", usage.ru_oublock);
    printf("IPC messages sent: %ld\n", usage.ru_msgsnd);
    printf("IPC messages received: %ld\n", usage.ru_msgrcv);
    printf("Signals received: %ld\n", usage.ru_nsignals);
    printf("Voluntary context switches: %ld\n", usage.ru_nvcsw);
    printf("Involuntary context switches: %ld\n", usage.ru_nivcsw);

    // Allocate a large block of memory
    char *buffer = malloc(10000000);

    // Get the memory usage statistics after allocating the memory
    getrusage(RUSAGE_SELF, &usage);

    // Print the memory usage statistics after allocating the memory
    printf("Memory usage after allocating a large block of memory:\n");
    printf("Maximum resident set size: %ld bytes\n", usage.ru_maxrss);
    printf("Integral shared memory size: %ld bytes\n", usage.ru_ixrss);
    printf("Integral unshared data size: %ld bytes\n", usage.ru_idrss);
    printf("Integral unshared stack size: %ld bytes\n", usage.ru_isrss);
    printf("Page reclaims: %ld\n", usage.ru_minflt);
    printf("Page faults: %ld\n", usage.ru_majflt);
    printf("Swaps: %ld\n", usage.ru_nswap);
    printf("Block input operations: %ld\n", usage.ru_inblock);
    printf("Block output operations: %ld\n", usage.ru_oublock);
    printf("IPC messages sent: %ld\n", usage.ru_msgsnd);
    printf("IPC messages received: %ld\n", usage.ru_msgrcv);
    printf("Signals received: %ld\n", usage.ru_nsignals);
    printf("Voluntary context switches: %ld\n", usage.ru_nvcsw);
    printf("Involuntary context switches: %ld\n", usage.ru_nivcsw);

    // Free the memory
    free(buffer);

    // Get the memory usage statistics after freeing the memory
    getrusage(RUSAGE_SELF, &usage);

    // Print the memory usage statistics after freeing the memory
    printf("Memory usage after freeing the large block of memory:\n");
    printf("Maximum resident set size: %ld bytes\n", usage.ru_maxrss);
    printf("Integral shared memory size: %ld bytes\n", usage.ru_ixrss);
    printf("Integral unshared data size: %ld bytes\n", usage.ru_idrss);
    printf("Integral unshared stack size: %ld bytes\n", usage.ru_isrss);
    printf("Page reclaims: %ld\n", usage.ru_minflt);
    printf("Page faults: %ld\n", usage.ru_majflt);
    printf("Swaps: %ld\n", usage.ru_nswap);
    printf("Block input operations: %ld\n", usage.ru_inblock);
    printf("Block output operations: %ld\n", usage.ru_oublock);
    printf("IPC messages sent: %ld\n", usage.ru_msgsnd);
    printf("IPC messages received: %ld\n", usage.ru_msgrcv);
    printf("Signals received: %ld\n", usage.ru_nsignals);
    printf("Voluntary context switches: %ld\n", usage.ru_nvcsw);
    printf("Involuntary context switches: %ld\n", usage.ru_nivcsw);

    return 0;
}