//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <sys/types.h>
#include <fcntl.h>
#include <errno.h>
#include <unistd.h>

#define BUFFERSIZE 8192 // Adjust this for faster/slower connections

int main() {
    int fd, bytes, totalbytes = 0;
    char buffer[BUFFERSIZE];
    struct timeval start, end;

    fd = open("http://speedtest.net/file/100MB.bin", O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Start the timer
    gettimeofday(&start, NULL);

    while ((bytes = read(fd, buffer, BUFFERSIZE)) > 0) {
        totalbytes += bytes;
    }

    if (bytes == -1) {
        perror("read");
        close(fd);
        return EXIT_FAILURE;
    }

    // Stop the timer
    gettimeofday(&end, NULL);

    close(fd);

    // Calculate the time taken
    double time_taken = (double)(end.tv_sec - start.tv_sec) + (double)(end.tv_usec - start.tv_usec) / 1000000.0;

    // Calculate the speed
    double speed = (double)totalbytes / time_taken;

    // Print the speed
    printf("Speed: %.2f MB/s\n", speed / (1024 * 1024));

    return EXIT_SUCCESS;
}