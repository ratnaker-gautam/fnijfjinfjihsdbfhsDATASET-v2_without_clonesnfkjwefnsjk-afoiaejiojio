//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <aio.h>
#include <errno.h>

#define BUF_SIZE 1024

struct file_op {
    int fd;
    char *buf;
    size_t len;
    struct aiocb aiocb;
};

void file_op_init(struct file_op *op, int fd, char *buf, size_t len) {
    op->fd = fd;
    op->buf = buf;
    op->len = len;
    memset(&op->aiocb, 0, sizeof(op->aiocb));
    op->aiocb.aio_fildes = fd;
    op->aiocb.aio_offset = 0;
    op->aiocb.aio_buf = buf;
    op->aiocb.aio_nbytes = len;
}

void file_op_destroy(struct file_op *op) {
    close(op->fd);
    free(op->buf);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    char *buf = malloc(BUF_SIZE);
    if (!buf) {
        perror("malloc");
        close(fd);
        return EXIT_FAILURE;
    }

    struct file_op op;
    file_op_init(&op, fd, buf, BUF_SIZE);

    if (aio_read(&op.aiocb) == -1) {
        perror("aio_read");
        file_op_destroy(&op);
        return EXIT_FAILURE;
    }

    while (aio_error(&op.aiocb) == EINPROGRESS) {
        usleep(1000);
    }

    if (aio_error(&op.aiocb) != 0) {
        perror("aio_error");
        file_op_destroy(&op);
        return EXIT_FAILURE;
    }

    printf("%s", op.buf);

    file_op_destroy(&op);

    return EXIT_SUCCESS;
}