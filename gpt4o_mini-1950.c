//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFFER_SIZE 100

void performShapeAction(const char *message) {
    if (strcmp(message, "circle") == 0) {
        printf("Child Process: Drawing a Circle!\n");
    } else if (strcmp(message, "square") == 0) {
        printf("Child Process: Drawing a Square!\n");
    } else if (strcmp(message, "triangle") == 0) {
        printf("Child Process: Drawing a Triangle!\n");
    } else if (strcmp(message, "exit") == 0) {
        printf("Child Process: Exiting...\n");
        exit(0);
    } else {
        printf("Child Process: Unknown shape command '%s', ignoring...\n", message);
    }
}

int main() {
    int pipefd[2]; // File descriptors for the pipe
    pid_t pid;
    char buffer[BUFFER_SIZE];

    // Create an unnamed pipe
    if (pipe(pipefd) == -1) {
        perror("pipe");
        return EXIT_FAILURE;
    }

    // Fork a child process
    pid = fork();
    if (pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }

    if (pid == 0) { // Child process
        close(pipefd[1]); // Close unused write end

        // Child process reads from the pipe
        while (read(pipefd[0], buffer, sizeof(buffer)) > 0) {
            performShapeAction(buffer);
        }

        close(pipefd[0]); // Close read end after done
        exit(0);

    } else { // Parent process
        close(pipefd[0]); // Close unused read end
        printf("Parent Process: Enter shape commands (circle, square, triangle) or 'exit' to quit:\n");
        
        // Continuously read user input
        while (1) {
            printf("Enter command: ");
            if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
                break; // Handle EOF or error
            }
            // Remove the newline character
            buffer[strcspn(buffer, "\n")] = 0;

            // Write command to pipe
            write(pipefd[1], buffer, strlen(buffer) + 1);

            if (strcmp(buffer, "exit") == 0) {
                break; // Exit the loop if 'exit' is entered
            }
        }

        close(pipefd[1]); // Close write end after done
        wait(NULL); // Wait for child process to complete
        printf("Parent Process: Child process has exited. Terminating program.\n");
    }

    return EXIT_SUCCESS;
}