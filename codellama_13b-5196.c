//Code Llama-13B DATASET v1.0 Category: System administration ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
    // Check if the number of arguments is correct
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <command> <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    // Open the input file
    int input_fd = open(argv[2], O_RDONLY);
    if (input_fd == -1) {
        perror("Error opening input file");
        return 1;
    }

    // Open the output file
    int output_fd = open(argv[3], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (output_fd == -1) {
        perror("Error opening output file");
        return 1;
    }

    // Create a pipe to communicate between the parent and child process
    int pipe_fds[2];
    if (pipe(pipe_fds) == -1) {
        perror("Error creating pipe");
        return 1;
    }

    // Fork a child process
    pid_t child_pid = fork();
    if (child_pid == -1) {
        perror("Error forking process");
        return 1;
    }

    // Parent process
    if (child_pid > 0) {
        // Close the write end of the pipe
        close(pipe_fds[1]);

        // Read from the pipe and write to the output file
        char buffer[1024];
        while (read(pipe_fds[0], buffer, sizeof(buffer)) > 0) {
            write(output_fd, buffer, strlen(buffer));
        }

        // Wait for the child process to exit
        wait(NULL);

        // Close the input file and output file
        close(input_fd);
        close(output_fd);

        return 0;
    }

    // Child process
    else {
        // Close the read end of the pipe
        close(pipe_fds[0]);

        // Redirect the input file to the read end of the pipe
        dup2(input_fd, STDIN_FILENO);

        // Close the input file and output file
        close(input_fd);
        close(output_fd);

        // Execute the command
        execlp(argv[1], argv[1], NULL);

        // Error handling
        perror("Error executing command");
        return 1;
    }

    return 0;
}