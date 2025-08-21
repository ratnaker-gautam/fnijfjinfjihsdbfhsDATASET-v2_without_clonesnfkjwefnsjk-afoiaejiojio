//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <sys/resource.h>

int main(int argc, char *argv[])
{
    struct timeval start, end;
    struct rusage usage;
    int i, j, k;
    char *buf;

    // Get the current time.
    gettimeofday(&start, NULL);

    // Allocate a buffer.
    buf = malloc(1024 * 1024);
    if (!buf)
    {
        perror("malloc");
        return EXIT_FAILURE;
    }

    // Fill the buffer with random data.
    for (i = 0; i < 1024 * 1024; i++)
    {
        buf[i] = rand() % 256;
    }

    // Access the buffer repeatedly.
    for (i = 0; i < 1000; i++)
    {
        for (j = 0; j < 1024 * 1024; j++)
        {
            k = buf[j];
        }
    }

    // Free the buffer.
    free(buf);

    // Get the current time again.
    gettimeofday(&end, NULL);

    // Calculate the elapsed time.
    double elapsed = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_usec - start.tv_usec) / 1000.0;

    // Print the elapsed time.
    printf("Elapsed time: %f ms\n", elapsed);

    // Get the resource usage.
    getrusage(RUSAGE_SELF, &usage);

    // Print the resource usage.
    printf("User CPU time: %ld.%06ld s\n", usage.ru_utime.tv_sec, usage.ru_utime.tv_usec);
    printf("System CPU time: %ld.%06ld s\n", usage.ru_stime.tv_sec, usage.ru_stime.tv_usec);
    printf("Maximum resident set size: %ld MB\n", usage.ru_maxrss / 1024);

    return EXIT_SUCCESS;
}