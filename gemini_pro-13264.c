//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BUF_SIZE 1024

int main(void) {
    int fd;
    char buf[BUF_SIZE];
    char *ptr;
    unsigned long long idle, total;

    // Open the /proc/stat file
    fd = open("/proc/stat", O_RDONLY);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    // Read the first line of the file
    if (read(fd, buf, BUF_SIZE) == -1) {
        perror("read");
        close(fd);
        return 1;
    }

    // Find the "cpu" line
    ptr = strstr(buf, "cpu ");
    if (ptr == NULL) {
        fprintf(stderr, "cpu line not found\n");
        close(fd);
        return 1;
    }

    // Parse the idle and total CPU times
    sscanf(ptr, "cpu %llu %llu", &idle, &total);

    // Calculate the CPU usage
    double usage = 100.0 - (idle * 100.0) / total;

    // Print the CPU usage
    printf("CPU usage: %.2f%%\n", usage);

    // Close the file
    close(fd);

    return 0;
}