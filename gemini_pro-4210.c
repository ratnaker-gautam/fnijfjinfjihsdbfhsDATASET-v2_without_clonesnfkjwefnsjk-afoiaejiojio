//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>

#define BUFSIZE 1024

int main() {
    int fd;
    char buf[BUFSIZE];
    char *p;
    int i, j;
    long long int total, idle, used;
    double cpu;

    // Open the /proc/stat file
    fd = open("/proc/stat", O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Read the first line of the file
    if (read(fd, buf, BUFSIZE) == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Close the file
    close(fd);

    // Parse the first line of the file
    p = strtok(buf, " ");
    for (i = 0; i < 9; i++) {
        p = strtok(NULL, " ");
    }

    // Get the total and idle CPU time
    total = 0;
    idle = 0;
    for (i = 0; i < 10; i++) {
        p = strtok(NULL, " ");
        total += atoll(p);
        if (i == 3) {
            idle = atoll(p);
        }
    }

    // Calculate the CPU usage
    used = total - idle;
    cpu = (double)used / (double)total * 100.0;

    // Print the CPU usage
    printf("CPU usage: %.2f%%\n", cpu);

    return EXIT_SUCCESS;
}