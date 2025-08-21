//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

// Open a log file and return a file descriptor
static int openlogfile(const char *path) {
    int fd = open(path, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd < 0) {
        perror("open");
        return -1;
    }
    return fd;
}

// Write a log message to a file descriptor
static void writelog(int fd, const char *message) {
    time_t now = time(NULL);
    struct tm *localnow = localtime(&now);
    char timestamp[20];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localnow);

    dprintf(fd, "%s: %s\n", timestamp, message);
}

// Main function
int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <log file path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the log file
    int fd = openlogfile(argv[1]);
    if (fd < 0) {
        return EXIT_FAILURE;
    }

    // Write some log messages
    writelog(fd, "Hello, world!");
    writelog(fd, "This is a test message.");
    writelog(fd, "Goodbye, world!");

    // Close the log file
    close(fd);

    return EXIT_SUCCESS;
}