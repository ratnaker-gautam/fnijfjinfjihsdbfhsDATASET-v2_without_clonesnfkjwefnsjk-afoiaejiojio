//GEMINI-pro DATASET v1.0 Category: System administration ; Style: protected
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
    int fd, size, bytes_read;
    char *buffer;

    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Open the file in read-only mode, with a permission of 0444.
    fd = open(argv[1], O_RDONLY);
    if (fd == -1)
    {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Get the size of the file.
    size = lseek(fd, 0, SEEK_END);
    if (size == -1)
    {
        perror("lseek");
        close(fd);
        exit(EXIT_FAILURE);
    }

    // Allocate a buffer to store the file contents.
    buffer = (char *)malloc(size);
    if (buffer == NULL)
    {
        perror("malloc");
        close(fd);
        exit(EXIT_FAILURE);
    }

    // Read the file contents into the buffer.
    bytes_read = read(fd, buffer, size);
    if (bytes_read == -1)
    {
        perror("read");
        free(buffer);
        close(fd);
        exit(EXIT_FAILURE);
    }

    // Close the file.
    close(fd);

    // Print the file contents to stdout.
    printf("%s", buffer);

    // Free the buffer.
    free(buffer);

    return EXIT_SUCCESS;
}