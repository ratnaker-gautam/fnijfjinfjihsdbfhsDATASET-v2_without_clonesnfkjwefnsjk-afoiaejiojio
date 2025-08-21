//MISTRAL-7B DATASET v1.0 Category: System administration ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAX_FILE_SIZE 1024 * 1024
#define MAX_LINE_LENGTH 256
#define MAX_NUM_LINES 64

void die(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char **argv) {

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <source> <destination>\n", argv[0]);
        exit(1);
    }

    int fd_src = open(argv[1], O_RDONLY);
    if (fd_src < 0) die("Can't open source file");

    struct stat st_src;
    if (fstat(fd_src, &st_src) < 0) die("Can't stat source file");

    int fd_dest = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd_dest < 0) die("Can't open destination file");

    if (st_src.st_size > MAX_FILE_SIZE) {
        fprintf(stderr, "Source file is too big to copy\n");
        close(fd_src);
        close(fd_dest);
        exit(1);
    }

    char buffer[MAX_LINE_LENGTH];
    ssize_t bytes_read;
    int num_lines = 0;

    while ((bytes_read = read(fd_src, buffer, MAX_LINE_LENGTH)) > 0) {
        size_t len = strlen(buffer);
        write(fd_dest, buffer, len);

        if (++num_lines >= MAX_NUM_LINES) {
            fprintf(stderr, "Too many lines in file to copy\n");
            close(fd_src);
            close(fd_dest);
            exit(1);
        }
    }

    if (bytes_read < 0) die("Error reading source file");

    close(fd_src);
    close(fd_dest);

    printf("Copied %d lines from %s to %s\n", num_lines, argv[1], argv[2]);

    // Fork a child process to print some introspection
    pid_t pid = fork();

    if (pid < 0) die("Can't fork");

    if (pid > 0) {
        int status;
        waitpid(pid, &status, 0);
        printf("Child process exited with status %d\n", WEXITSTATUS(status));
    } else {
        execlp("/bin/sh", "sh", "-c", "echo \"Hello from child process!\"", (char *)0);
        perror("Failed to execute shell command");
        exit(1);
    }

    return 0;
}