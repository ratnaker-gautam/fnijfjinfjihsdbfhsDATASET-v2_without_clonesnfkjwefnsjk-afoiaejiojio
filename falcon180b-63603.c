//Falcon-180B DATASET v1.0 Category: Error handling ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int i, n, fd;
    char buffer[1024];
    struct stat st;

    // Check if the correct number of arguments are provided
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open the file for reading
    fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        return 1;
    }

    // Get the size of the file
    if (fstat(fd, &st) == -1) {
        perror("Error getting file size");
        close(fd);
        return 1;
    }

    // Read the file into memory
    n = read(fd, buffer, st.st_size);
    if (n == -1) {
        perror("Error reading file");
        close(fd);
        return 1;
    }

    // Print the contents of the file
    printf("File contents:\n%s", buffer);

    // Close the file descriptor
    close(fd);

    return 0;
}