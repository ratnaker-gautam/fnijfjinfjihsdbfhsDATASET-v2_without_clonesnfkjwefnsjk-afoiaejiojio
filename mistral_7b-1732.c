//MISTRAL-7B DATASET v1.0 Category: Recursive ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include <sys/wait.h>

#define MAX_DEPTH 1000
#define BUFFER_SIZE 1024

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void check_args(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        exit(EXIT_FAILURE);
    }
}

void check_file(const char *filename) {
    struct stat st;

    if (stat(filename, &st) == -1) {
        die("stat: ");
    }

    if (!S_ISREG(st.st_mode)) {
        fprintf(stderr, "%s is not a regular file\n", filename);
        exit(EXIT_FAILURE);
    }
}

int recursive_read(int fd, char *buffer, int depth) {
    ssize_t nread;

    if (depth >= MAX_DEPTH) {
        fprintf(stderr, "Depth limit reached: %d\n", depth);
        return -1;
    }

    nread = read(fd, buffer, BUFFER_SIZE);
    if (nread <= 0) {
        if (errno == EAGAIN) {
            return recursive_read(fd, buffer, depth + 1);
        } else {
            perror("read: ");
            return -1;
        }
    }

    printf("Depth: %d, Size: %ld, Content: %.*s...\n", depth, (long)nread, (size_t)nread - 1, buffer);
    return nread;
}

int main(int argc, char **argv) {
    int fd, status;
    pid_t pid;
    char buffer[BUFFER_SIZE];

    check_args(argc, argv);
    check_file(argv[1]);

    fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        die("open: ");
    }

    pid = fork();

    if (pid < 0) {
        perror("fork: ");
        close(fd);
        exit(EXIT_FAILURE);
    }

    if (pid > 0) {
        waitpid(pid, &status, 0);
        close(fd);
        exit(EXIT_SUCCESS);
    }

    recursive_read(fd, buffer, 0);
    close(fd);
    exit(EXIT_SUCCESS);
}