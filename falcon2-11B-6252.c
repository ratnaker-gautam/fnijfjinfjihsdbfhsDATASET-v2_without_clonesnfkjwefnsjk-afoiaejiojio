//Falcon2-11B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: asynchronous
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/time.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define MAX_NUMBER_OF_FIBONACCI_NUMBERS 1000000

// Function to calculate the next number in the Fibonacci sequence
int fibonacci(int n) {
    if (n == 0)
        return 0;
    if (n == 1)
        return 1;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

void print_fibonacci_sequence(int start, int end) {
    int n;
    for (n = start; n <= end; n++)
        printf("%d ", fibonacci(n));
    printf("\n");
}

int main(int argc, char *argv[]) {
    int fd;
    int n;
    char buffer[BUFFER_SIZE];

    // Open a file for writing
    fd = open("fibonacci_sequence.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    // Generate Fibonacci sequence
    struct timeval start_time;
    gettimeofday(&start_time, NULL);
    for (n = 0; n < MAX_NUMBER_OF_FIBONACCI_NUMBERS; n++) {
        fibonacci(n);
        if (n % 1000 == 0)
            print_fibonacci_sequence(0, n);
    }
    struct timeval end_time;
    gettimeofday(&end_time, NULL);
    double elapsed_time = (end_time.tv_sec - start_time.tv_sec) * 1000000 + (end_time.tv_usec - start_time.tv_usec);
    printf("Elapsed time: %f seconds\n", elapsed_time);

    // Write Fibonacci sequence to file
    int written;
    while ((written = write(fd, buffer, BUFFER_SIZE)) > 0) {
        memmove(buffer, buffer + written, BUFFER_SIZE - written);
    }

    // Close file
    close(fd);

    return 0;
}