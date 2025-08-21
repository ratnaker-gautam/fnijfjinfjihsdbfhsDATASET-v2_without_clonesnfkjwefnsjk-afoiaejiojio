//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024

int main() {
    char buffer[BUFFER_SIZE];
    int cpu_usage = 0;

    // Open the file containing CPU usage information
    int fd = open("/proc/stat", O_RDONLY);
    if (fd == -1) {
        printf("Error: Failed to open /proc/stat\n");
        exit(1);
    }

    // Read the CPU usage information
    int bytes_read = read(fd, buffer, BUFFER_SIZE);
    if (bytes_read == -1) {
        printf("Error: Failed to read from /proc/stat\n");
        exit(1);
    }

    // Close the file
    close(fd);

    // Parse the CPU usage information from the buffer
    char *token = strtok(buffer, " ");
    while (token!= NULL) {
        if (strcmp(token, "cpu") == 0) {
            token = strtok(NULL, " ");
            while (token!= NULL) {
                if (strcmp(token, "user") == 0) {
                    token = strtok(NULL, " ");
                    cpu_usage += atoi(token);
                }
                token = strtok(NULL, " ");
            }
        }
        token = strtok(NULL, " ");
    }

    // Print the CPU usage
    printf("CPU usage: %d%\n", cpu_usage);

    return 0;
}