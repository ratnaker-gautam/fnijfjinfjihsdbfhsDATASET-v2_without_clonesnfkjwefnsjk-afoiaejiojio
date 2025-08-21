//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BUF_SIZE 1024

typedef struct {
    char *path1;
    char *path2;
    int fd1;
    int fd2;
} args_t;

void *sync_files(void *arg) {
    args_t *args = (args_t *)arg;

    char buf1[BUF_SIZE], buf2[BUF_SIZE];
    int n1, n2;

    while (1) {
        // Read from file 1
        n1 = read(args->fd1, buf1, BUF_SIZE);
        if (n1 <= 0) break;

        // Write to file 2
        write(args->fd2, buf1, n1);

        // Read from file 2
        n2 = read(args->fd2, buf2, BUF_SIZE);
        if (n2 <= 0) break;

        // Write to file 1
        write(args->fd1, buf2, n2);
    }

    return NULL;
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <path1> <path2>\n", argv[0]);
        return EXIT_FAILURE;
    }

    args_t args;
    args.path1 = argv[1];
    args.path2 = argv[2];

    // Open files
    args.fd1 = open(args.path1, O_RDWR);
    if (args.fd1 < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    args.fd2 = open(args.path2, O_RDWR);
    if (args.fd2 < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Create thread
    pthread_t tid;
    if (pthread_create(&tid, NULL, sync_files, &args) != 0) {
        perror("pthread_create");
        return EXIT_FAILURE;
    }

    // Join thread
    if (pthread_join(tid, NULL) != 0) {
        perror("pthread_join");
        return EXIT_FAILURE;
    }

    // Close files
    close(args.fd1);
    close(args.fd2);

    return EXIT_SUCCESS;
}