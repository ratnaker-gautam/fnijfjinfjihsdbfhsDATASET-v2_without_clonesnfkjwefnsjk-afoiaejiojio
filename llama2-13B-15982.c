//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define BUFFER_SIZE 1024

void* my_malloc(size_t size) {
    void* p = malloc(size);
    if (p == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    return p;
}

void my_free(void* p) {
    free(p);
}

void* my_read(int fd, size_t size) {
    void* p = malloc(size);
    ssize_t ret = read(fd, p, size);
    if (ret < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }
    return p;
}

void my_write(int fd, void* data, size_t size) {
    ssize_t ret = write(fd, data, size);
    if (ret < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }
}

void my_async_read(int fd, size_t size) {
    void* p = my_malloc(size);
    if (p == NULL) {
        exit(EXIT_FAILURE);
    }
    ssize_t ret = read(fd, p, size);
    if (ret < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }
    printf("Read %zu bytes from fd %d\n", size, fd);
    my_free(p);
}

void my_async_write(int fd, void* data, size_t size) {
    ssize_t ret = write(fd, data, size);
    if (ret < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }
    printf("Wrote %zu bytes to fd %d\n", size, fd);
}

int main() {
    int fds[2];
    char buffer[BUFFER_SIZE];

    // Create a pipe
    if (pipe(fds) < 0) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    // Fork a child process
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if (pid == 0) {
        // Child process
        my_async_read(fds[0], BUFFER_SIZE);
        my_async_write(fds[1], buffer, BUFFER_SIZE);
    } else {
        // Parent process
        my_async_write(fds[1], buffer, BUFFER_SIZE);
        my_async_read(fds[0], BUFFER_SIZE);
    }

    return 0;
}