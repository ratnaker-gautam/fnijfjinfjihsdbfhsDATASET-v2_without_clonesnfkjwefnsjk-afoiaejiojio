//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#define BUF_SIZE 1024

/* Function to read the contents of a file */
int read_file(char *filename, char *buffer) {
    int fd;
    int nbytes;
    int total_bytes = 0;

    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        printf("Error: Could not open file %s\n", filename);
        return -1;
    }

    while ((nbytes = read(fd, buffer + total_bytes, BUF_SIZE - total_bytes)) > 0) {
        total_bytes += nbytes;
    }

    close(fd);
    buffer[total_bytes] = '\0';
    return total_bytes;
}

/* Function to parse the contents of the proc/stat file */
int parse_stat_file(char *buffer) {
    char *token;
    int cpu_usage = 0;
    int i;

    token = strtok(buffer, " ");
    for (i = 0; i < 2; i++) {
        token = strtok(NULL, " ");
    }
    cpu_usage = atoi(token);

    return cpu_usage;
}

/* Function to print the current CPU usage */
void print_cpu_usage(int cpu_usage) {
    printf("Current CPU usage: %d%%\n", cpu_usage);
}

/* Main function */
int main() {
    char buffer[BUF_SIZE];
    int cpu_usage;

    if (read_file("/proc/stat", buffer) == -1) {
        return 1;
    }

    cpu_usage = parse_stat_file(buffer);
    print_cpu_usage(cpu_usage);

    return 0;
}