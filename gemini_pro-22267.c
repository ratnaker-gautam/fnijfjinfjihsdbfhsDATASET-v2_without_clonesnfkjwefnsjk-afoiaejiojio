//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

int main() {
    int fd;
    char buf[1024];
    pid_t pid;

    // Open the file to be optimized
    fd = open("file.txt", O_RDWR);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Read the file into a buffer
    ssize_t bytes_read = read(fd, buf, sizeof(buf));
    if (bytes_read == -1) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Close the file
    close(fd);

    // Fork a child process
    pid = fork();
    if (pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }

    // Child process: optimize the file
    if (pid == 0) {
        // Optimize the file using a system call
        system("btrfs filesystem defragment file.txt");

        // Exit the child process
        exit(EXIT_SUCCESS);
    }

    // Parent process: wait for the child process to finish
    int status;
    wait(&status);

    // Check the exit status of the child process
    if (WIFEXITED(status) && WEXITSTATUS(status) == EXIT_SUCCESS) {
        printf("File optimized successfully.\n");
    } else {
        printf("Error optimizing file.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}