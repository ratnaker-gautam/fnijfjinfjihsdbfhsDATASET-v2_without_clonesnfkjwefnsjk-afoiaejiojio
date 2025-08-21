//GEMINI-pro DATASET v1.0 Category: System administration ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFSZ 1024
#define PARANOID

int main(int argc, char *argv[]) {
    int fd, n;
    char buf[BUFFSZ];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    // Open the file in paranoid mode
#ifdef PARANOID
    fd = open(argv[1], O_RDONLY | O_NOFOLLOW | O_CLOEXEC);
#else
    fd = open(argv[1], O_RDONLY);
#endif

    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Read the file contents
    while ((n = read(fd, buf, BUFFSZ)) > 0) {
        // Check for errors
        if (n == -1) {
            perror("read");
            exit(1);
        }

        // Write the data to stdout
        if (write(STDOUT_FILENO, buf, n) == -1) {
            perror("write");
            exit(1);
        }
    }

    // Close the file
    if (close(fd) == -1) {
        perror("close");
        exit(1);
    }

    return 0;
}