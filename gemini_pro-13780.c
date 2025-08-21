//GEMINI-pro DATASET v1.0 Category: System administration ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <errno.h>

#define BUF_SIZE 4096

int main(int argc, char **argv)
{
    int fd;
    char buf[BUF_SIZE];
    int n;
    int i;
    char *p;

    // Check arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Open file
    fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Read file
    while ((n = read(fd, buf, BUF_SIZE)) > 0) {
        // Process data
        for (i = 0; i < n; i++) {
            // Check for newline
            if (buf[i] == '\n') {
                // Null-terminate string
                buf[i] = '\0';

                // Print string
                printf("%s\n", buf);

                // Reset string
                buf[0] = '\0';
            }
        }
    }

    // Check for errors
    if (n < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Close file
    close(fd);

    // Exit
    exit(EXIT_SUCCESS);
}