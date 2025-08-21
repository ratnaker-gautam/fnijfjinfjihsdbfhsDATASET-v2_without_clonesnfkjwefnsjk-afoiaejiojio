//GEMINI-pro DATASET v1.0 Category: System administration ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define BUFF_SIZE 4096

int main(int argc, char *argv[])
{
    int fd1, fd2, nbytes;
    char buf[BUFF_SIZE];

    // Check the number of arguments
    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s <source_file> <destination_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Open the source file for reading
    fd1 = open(argv[1], O_RDONLY);
    if (fd1 == -1)
    {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Open the destination file for writing
    fd2 = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
    if (fd2 == -1)
    {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Copy the contents of the source file to the destination file
    while ((nbytes = read(fd1, buf, BUFF_SIZE)) > 0)
    {
        if (write(fd2, buf, nbytes) == -1)
        {
            perror("write");
            exit(EXIT_FAILURE);
        }
    }

    // Check for errors
    if (nbytes == -1)
    {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Close the files
    if (close(fd1) == -1 || close(fd2) == -1)
    {
        perror("close");
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}