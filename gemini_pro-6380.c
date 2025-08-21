//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#include <unistd.h>
#include <errno.h>
#include <time.h>

#include <sys/time.h>

#define BUF_SIZE 8192

int main(int argc, char *argv[])
{
    int fd;
    char *buf;
    int bytes_read;
    int total_bytes_read = 0;
    struct timeval start, end;
    double elapsed_time;

    if (argc != 2)
    {
        printf("Usage: %s <file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    fd = open(argv[1], O_RDONLY);
    if (fd == -1)
    {
        perror("open");
        exit(EXIT_FAILURE);
    }

    buf = malloc(BUF_SIZE);
    if (buf == NULL)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    gettimeofday(&start, NULL);

    while ((bytes_read = read(fd, buf, BUF_SIZE)) > 0)
    {
        total_bytes_read += bytes_read;
    }

    if (bytes_read == -1)
    {
        perror("read");
        exit(EXIT_FAILURE);
    }

    gettimeofday(&end, NULL);

    elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;

    printf("Throughput: %.2f MB/s\n", (double)total_bytes_read / elapsed_time / 1000000.0);

    free(buf);
    close(fd);

    return EXIT_SUCCESS;
}