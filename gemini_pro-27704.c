//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: inquisitive
// A thought-provoking IPC program to foster inquiry and innovation!

#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int pipe_fds[2];
    pid_t child_pid;

    // Create a pipe for parent-child communication
    if (pipe(pipe_fds) == -1) {
        perror("pipe");
        return EXIT_FAILURE;
    }

    // Fork a child process
    child_pid = fork();
    if (child_pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }

    if (child_pid == 0) { // Child process
        // Close the read end of the pipe
        close(pipe_fds[0]);

        // Write a message to the parent
        char *message = "O curious parent, what wisdom do you seek?";
        write(pipe_fds[1], message, strlen(message) + 1);

        // Close the write end of the pipe
        close(pipe_fds[1]);
    } else { // Parent process
        // Close the write end of the pipe
        close(pipe_fds[1]);

        // Read the response from the child
        char buffer[256];
        memset(buffer, 0, sizeof(buffer));
        read(pipe_fds[0], buffer, sizeof(buffer) - 1);

        // Print the child's message
        printf("Child's response: %s\n", buffer);

        // Analyze the child's response... (imagine engaging in deep thought here)

        // Wait for the child to finish
        wait(NULL);

        // Close the read end of the pipe
        close(pipe_fds[0]);
    }

    return EXIT_SUCCESS;
}