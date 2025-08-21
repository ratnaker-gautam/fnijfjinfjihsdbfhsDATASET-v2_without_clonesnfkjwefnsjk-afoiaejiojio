//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BUF_SIZE 4096

int main(int argc, char *argv[])
{
    int fd_in, fd_out;
    struct stat st_in;
    char *buf;
    ssize_t bytes_read;

    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s <input file> <output file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    if ((fd_in = open(argv[1], O_RDONLY)) == -1)
    {
        perror(argv[1]);
        return EXIT_FAILURE;
    }

    if (fstat(fd_in, &st_in) == -1)
    {
        perror("fstat");
        close(fd_in);
        return EXIT_FAILURE;
    }

    if ((buf = malloc(st_in.st_size)) == NULL)
    {
        perror("malloc");
        close(fd_in);
        return EXIT_FAILURE;
    }

    bytes_read = read(fd_in, buf, st_in.st_size);
    if (bytes_read != st_in.st_size)
    {
        perror("read");
        close(fd_in);
        free(buf);
        return EXIT_FAILURE;
    }

    close(fd_in);

    if ((fd_out = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644)) == -1)
    {
        perror(argv[2]);
        free(buf);
        return EXIT_FAILURE;
    }

    if (write(fd_out, buf, st_in.st_size) != st_in.st_size)
    {
        perror("write");
        close(fd_out);
        free(buf);
        return EXIT_FAILURE;
    }

    close(fd_out);
    free(buf);

    return EXIT_SUCCESS;
}