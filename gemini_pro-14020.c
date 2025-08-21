//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define BUFSIZE 1024

typedef struct {
    char *src;
    char *dest;
} args_t;

void *copy_file(void *arg) {
    args_t *args = (args_t *)arg;

    int src_fd = open(args->src, O_RDONLY);
    if (src_fd < 0) {
        perror("open");
        return NULL;
    }

    int dest_fd = open(args->dest, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dest_fd < 0) {
        perror("open");
        return NULL;
    }

    char buf[BUFSIZE];
    int nread;
    while ((nread = read(src_fd, buf, BUFSIZE)) > 0) {
        if (write(dest_fd, buf, nread) != nread) {
            perror("write");
            return NULL;
        }
    }

    if (nread < 0) {
        perror("read");
        return NULL;
    }

    close(src_fd);
    close(dest_fd);

    return NULL;
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <src> <dest>\n", argv[0]);
        return 1;
    }

    struct stat statbuf;
    if (stat(argv[1], &statbuf) != 0) {
        perror("stat");
        return 1;
    }

    if (!S_ISREG(statbuf.st_mode)) {
        fprintf(stderr, "%s is not a regular file\n", argv[1]);
        return 1;
    }

    args_t args = { .src = argv[1], .dest = argv[2] };

    pthread_t tid;
    if (pthread_create(&tid, NULL, copy_file, &args) != 0) {
        perror("pthread_create");
        return 1;
    }

    if (pthread_join(tid, NULL) != 0) {
        perror("pthread_join");
        return 1;
    }

    return 0;
}