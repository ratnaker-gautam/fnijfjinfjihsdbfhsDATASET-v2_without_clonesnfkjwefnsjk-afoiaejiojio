//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_BUF_SIZE 4096

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *filename = argv[1];

    int fd = open(filename, O_RDONLY);
    if (fd == -1)
    {
        perror("open");
        exit(EXIT_FAILURE);
    }

    struct stat statbuf;
    if (fstat(fd, &statbuf) == -1)
    {
        perror("fstat");
        exit(EXIT_FAILURE);
    }

    char *buf = malloc(MAX_BUF_SIZE);
    if (buf == NULL)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    ssize_t nbytes;
    while ((nbytes = read(fd, buf, MAX_BUF_SIZE)) > 0)
    {
        // Do something with the data in buf...
    }

    if (nbytes == -1)
    {
        perror("read");
        exit(EXIT_FAILURE);
    }

    free(buf);
    close(fd);

    printf("File: %s\n", filename);
    printf("Size: %ld bytes\n", statbuf.st_size);
    printf("Last modified: %s", ctime(&statbuf.st_mtime));

    return EXIT_SUCCESS;
}