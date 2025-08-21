//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

int main() {
    // Get the name of the file that contains the CPU usage information
    char *filename = "/proc/stat";

    // Open the file
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Read the file contents into a buffer
    char buffer[1024];
    int nbytes = read(fd, buffer, sizeof(buffer));
    if (nbytes == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Close the file
    close(fd);

    // Parse the file contents to get the CPU usage information
    char *line = strtok(buffer, "\n");
    while (line != NULL) {
        if (strncmp(line, "cpu ", 4) == 0) {
            // Get the CPU usage information from the line
            char *fields[10];
            int num_fields = 0;
            char *field = strtok(line, " ");
            while (field != NULL) {
                fields[num_fields++] = field;
                field = strtok(NULL, " ");
            }

            // Print the CPU usage information
            printf("CPU usage: %s\n", fields[2]);
        }

        // Get the next line
        line = strtok(NULL, "\n");
    }

    return 0;
}