//GEMINI-pro DATASET v1.0 Category: File handling ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

int main(int argc, char *argv[])
{
    // Check if the correct number of arguments was provided.
    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s <input file> <output file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the input file for reading.
    int fd_in = open(argv[1], O_RDONLY);
    if (fd_in == -1)
    {
        perror("open");
        return EXIT_FAILURE;
    }

    // Open the output file for writing.
    int fd_out = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_out == -1)
    {
        perror("open");
        return EXIT_FAILURE;
    }

    // Buffer to hold the data read from the input file.
    char buffer[1024];
    ssize_t bytes_read;

    // Read from the input file and write to the output file until there is no more data to read.
    while ((bytes_read = read(fd_in, buffer, sizeof(buffer))) > 0)
    {
        if (write(fd_out, buffer, bytes_read) == -1)
        {
            perror("write");
            return EXIT_FAILURE;
        }
    }

    // Check for errors while reading from the input file.
    if (bytes_read == -1)
    {
        perror("read");
        return EXIT_FAILURE;
    }

    // Close the input and output files.
    close(fd_in);
    close(fd_out);

    return EXIT_SUCCESS;
}