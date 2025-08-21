//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define BUF_SIZE 4096

typedef struct {
    int fd;
    char *buf;
    size_t len;
    size_t offset;
    unsigned int checksum;
} file_checksum_t;

void file_checksum_init(file_checksum_t *fc, int fd) {
    fc->fd = fd;
    fc->buf = malloc(BUF_SIZE);
    if (fc->buf == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    fc->len = 0;
    fc->offset = 0;
    fc->checksum = 0;
}

void file_checksum_destroy(file_checksum_t *fc) {
    free(fc->buf);
}

int file_checksum_read(file_checksum_t *fc) {
    ssize_t n;
    
    n = read(fc->fd, fc->buf, BUF_SIZE);
    if (n == -1) {
        perror("read");
        return -1;
    }
    fc->len = n;
    fc->offset += n;
    return n;
}

unsigned int file_checksum_update(file_checksum_t *fc) {
    unsigned int i;
    
    for (i = 0; i < fc->len; i++) {
        fc->checksum += fc->buf[i];
    }
    return fc->checksum;
}

int main(int argc, char *argv[]) {
    int fd;
    file_checksum_t fc;
    int n;
    unsigned int checksum;
    
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    
    fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }
    
    file_checksum_init(&fc, fd);
    
    while ((n = file_checksum_read(&fc)) > 0) {
        file_checksum_update(&fc);
    }
    
    if (n == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }
    
    checksum = fc.checksum;
    
    file_checksum_destroy(&fc);
    
    printf("Checksum: %u\n", checksum);
    
    return EXIT_SUCCESS;
}