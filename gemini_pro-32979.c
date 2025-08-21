//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

typedef struct {
    int fd;
    char *buf;
    size_t size;
} file_t;

void *async_read(void *arg) {
    file_t *file = (file_t *)arg;
    ssize_t nbytes;

    nbytes = read(file->fd, file->buf, file->size);
    if (nbytes < 0) {
        perror("read");
        return NULL;
    }

    return (void *)nbytes;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    struct stat statbuf;
    if (fstat(fd, &statbuf) < 0) {
        perror("fstat");
        return EXIT_FAILURE;
    }

    file_t file = {
        .fd = fd,
        .buf = malloc(statbuf.st_size),
        .size = statbuf.st_size,
    };

    pthread_t tid;
    if (pthread_create(&tid, NULL, async_read, &file) < 0) {
        perror("pthread_create");
        return EXIT_FAILURE;
    }

    void *result;
    if (pthread_join(tid, &result) < 0) {
        perror("pthread_join");
        return EXIT_FAILURE;
    }

    ssize_t nbytes = (ssize_t)result;
    if (nbytes > 0) {
        printf("Read %zd bytes from file: %s\n", nbytes, argv[1]);
    } else {
        fprintf(stderr, "Error reading file: %s\n", argv[1]);
    }

    free(file.buf);
    close(fd);

    return EXIT_SUCCESS;
}