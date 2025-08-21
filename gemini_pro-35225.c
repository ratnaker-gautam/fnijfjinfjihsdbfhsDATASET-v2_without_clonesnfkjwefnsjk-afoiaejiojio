//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <pthread.h>

typedef struct {
    int fd;
    char *buf;
    size_t size;
} read_buf_t;

void *reader_thread(void *arg) {
    read_buf_t *rb = (read_buf_t *)arg;

    while (1) {
        ssize_t n = read(rb->fd, rb->buf, rb->size);

        if (n == -1) {
            perror("read");
            pthread_exit(NULL);
        } else if (n == 0) {
            break;
        }

        // Process the data in the buffer here
    }

    pthread_exit(NULL);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int fd = open(argv[1], O_RDONLY);

    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    struct stat st;

    if (fstat(fd, &st) == -1) {
        perror("fstat");
        close(fd);
        return EXIT_FAILURE;
    }

    char *buf = malloc(st.st_size);

    if (buf == NULL) {
        perror("malloc");
        close(fd);
        return EXIT_FAILURE;
    }

    read_buf_t rb = {
        .fd = fd,
        .buf = buf,
        .size = st.st_size,
    };

    pthread_t tid;

    if (pthread_create(&tid, NULL, reader_thread, &rb) != 0) {
        perror("pthread_create");
        free(buf);
        close(fd);
        return EXIT_FAILURE;
    }

    // Do other stuff here while the reader thread is running

    pthread_join(tid, NULL);

    free(buf);
    close(fd);

    return EXIT_SUCCESS;
}