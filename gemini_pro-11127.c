//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

int main() {
    // Create a named pipe
    if (mkfifo("mypipe", 0666) == -1) {
        perror("Error creating named pipe");
        return EXIT_FAILURE;
    }

    // Fork a child process
    pid_t child_pid = fork();
    if (child_pid == -1) {
        perror("Error forking child process");
        return EXIT_FAILURE;
    }

    // Child process: write to pipe
    if (child_pid == 0) {
        int fd = open("mypipe", O_WRONLY);
        if (fd == -1) {
            perror("Error opening pipe for writing");
            return EXIT_FAILURE;
        }

        // Write a message to the pipe
        const char *message = "Hello from the child process!\n";
        if (write(fd, message, strlen(message)) == -1) {
            perror("Error writing to pipe");
            return EXIT_FAILURE;
        }

        close(fd);
        return EXIT_SUCCESS;
    }

    // Parent process: read from pipe
    else {
        int fd = open("mypipe", O_RDONLY);
        if (fd == -1) {
            perror("Error opening pipe for reading");
            return EXIT_FAILURE;
        }

        // Read a message from the pipe
        char buffer[1024];
        int bytes_read = read(fd, buffer, sizeof(buffer));
        if (bytes_read == -1) {
            perror("Error reading from pipe");
            return EXIT_FAILURE;
        }

        // Print the message to stdout
        printf("Message from the child process: %s", buffer);

        close(fd);
        return EXIT_SUCCESS;
    }

    return EXIT_SUCCESS;
}