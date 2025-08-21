//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>

#define PROC_SIZE 1024

void signal_handler(int signum) {
    printf("Received signal %d. Exiting...\n", signum);
    exit(0);
}

int main(int argc, char *argv[]) {
    // Register signal handler
    signal(SIGINT, signal_handler);

    // Open /proc/self/status
    int fd = open("/proc/self/status", O_RDONLY);
    if (fd < 0) {
        perror("open");
        exit(1);
    }

    // Read process status
    char buf[PROC_SIZE];
    int nread = read(fd, buf, PROC_SIZE);
    if (nread < 0) {
        perror("read");
        exit(1);
    }

    // Parse process status
    char *p = buf;
    while (p != NULL) {
        // Find the next line
        char *newline = strchr(p, '\n');
        if (newline == NULL) {
            break;
        }

        // Parse the line
        char *key = strtok(p, ":");
        char *value = strtok(NULL, "\n");
        if (key == NULL || value == NULL) {
            p = newline + 1;
            continue;
        }

        // Print the line
        printf("%s: %s\n", key, value);

        // Advance to the next line
        p = newline + 1;
    }

    // Close /proc/self/status
    close(fd);

    return 0;
}