//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

int main() {
    // Create a FIFO
    if (mkfifo("myfifo", 0666) == -1) {
        perror("mkfifo");
        return EXIT_FAILURE;
    }

    // Fork a child process
    pid_t child_pid = fork();
    if (child_pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }

    // Child process
    if (child_pid == 0) {
        // Open the FIFO for writing
        int fd = open("myfifo", O_WRONLY);
        if (fd == -1) {
            perror("open");
            return EXIT_FAILURE;
        }

        // Write to the FIFO
        char *message = "Hello from the child process!";
        if (write(fd, message, strlen(message)) == -1) {
            perror("write");
            return EXIT_FAILURE;
        }

        // Close the FIFO
        if (close(fd) == -1) {
            perror("close");
            return EXIT_FAILURE;
        }

        return EXIT_SUCCESS;
    }

    // Parent process
    else {
        // Open the FIFO for reading
        int fd = open("myfifo", O_RDONLY);
        if (fd == -1) {
            perror("open");
            return EXIT_FAILURE;
        }

        // Read from the FIFO
        char buffer[1024];
        if (read(fd, buffer, sizeof(buffer)) == -1) {
            perror("read");
            return EXIT_FAILURE;
        }

        // Print the message from the child process
        printf("Received message from child process: %s\n", buffer);

        // Close the FIFO
        if (close(fd) == -1) {
            perror("close");
            return EXIT_FAILURE;
        }

        // Wait for the child process to terminate
        int status;
        if (waitpid(child_pid, &status, 0) == -1) {
            perror("waitpid");
            return EXIT_FAILURE;
        }

        return EXIT_SUCCESS;
    }

    return EXIT_SUCCESS;
}