//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

int main() {
    char buf[1024];
    int fd;

    // Open /proc/loadavg
    fd = open("/proc/loadavg", O_RDONLY);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    // Read the file
    if (read(fd, buf, sizeof(buf)) < 0) {
        perror("read");
        return 1;
    }

    // Close the file
    close(fd);

    // Parse the file
    printf("Load average: %s\n", buf);

    // Print the system uptime
    printf("Uptime: ");
    if (read(open("/proc/uptime", O_RDONLY), buf, sizeof(buf)) < 0) {
        perror("read");
        return 1;
    }
    char *s = strtok(buf, " ");
    printf("%s seconds\n", s);

    // Print the number of processes
    printf("Processes: ");
    if (read(open("/proc/sys/kernel/pid_max", O_RDONLY), buf, sizeof(buf)) < 0) {
        perror("read");
        return 1;
    }
    printf("%s\n", buf);

    // Print the number of threads
    printf("Threads: ");
    if (read(open("/proc/sys/kernel/threads-max", O_RDONLY), buf, sizeof(buf)) < 0) {
        perror("read");
        return 1;
    }
    printf("%s\n", buf);

    return 0;
}