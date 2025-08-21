//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

#define BUF_SIZE 256

int main(int argc, char *argv[]) {
    // Check arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <process_name>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open /proc/<pid>/stat
    char proc_path[BUF_SIZE];
    snprintf(proc_path, BUF_SIZE, "/proc/%s/stat", argv[1]);
    int fd = open(proc_path, O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Read first line of /proc/<pid>/stat
    char line[BUF_SIZE];
    ssize_t nbytes = read(fd, line, BUF_SIZE - 1);
    if (nbytes == -1) {
        perror("read");
        close(fd);
        return EXIT_FAILURE;
    }
    line[nbytes] = '\0';

    // Parse CPU usage from /proc/<pid>/stat
    char *fields[15];
    int i = 0;
    char *token = strtok(line, " ");
    while (token != NULL) {
        fields[i++] = token;
        token = strtok(NULL, " ");
    }

    // Calculate CPU usage
    unsigned long long total_time = 0;
    for (int i = 13; i < 17; i++) {
        total_time += strtoull(fields[i], NULL, 10);
    }

    unsigned long long cpu_time = strtoull(fields[13], NULL, 10);
    double cpu_usage = (double)cpu_time / (double)total_time * 100.0;

    // Print CPU usage
    printf("CPU usage: %.2f%%\n", cpu_usage);

    // Close /proc/<pid>/stat
    close(fd);

    return EXIT_SUCCESS;
}