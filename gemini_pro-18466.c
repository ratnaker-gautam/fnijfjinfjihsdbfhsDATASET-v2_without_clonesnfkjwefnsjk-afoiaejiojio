//GEMINI-pro DATASET v1.0 Category: System administration ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>

int main() {
    // Create a FIFO for communication between parent and child processes
    if (mkfifo("/tmp/fifo", 0666) == -1) {
        perror("mkfifo");
        exit(1);
    }

    // Fork a child process
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    // Parent process: Write to the FIFO
    if (pid > 0) {
        int fd = open("/tmp/fifo", O_WRONLY);
        if (fd == -1) {
            perror("open");
            exit(1);
        }

        const char* message = "Hello from the parent process!";
        if (write(fd, message, strlen(message)) == -1) {
            perror("write");
            exit(1);
        }

        close(fd);
    }
    // Child process: Read from the FIFO
    else {
        int fd = open("/tmp/fifo", O_RDONLY);
        if (fd == -1) {
            perror("open");
            exit(1);
        }

        char buffer[1024];
        if (read(fd, buffer, sizeof(buffer)) == -1) {
            perror("read");
            exit(1);
        }

        printf("Received from the parent process: %s\n", buffer);

        close(fd);
    }

    // Unlink the FIFO
    if (unlink("/tmp/fifo") == -1) {
        perror("unlink");
        exit(1);
    }

    return 0;
}