//GEMINI-pro DATASET v1.0 Category: System administration ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// The main function is the entry point of the program.
int main() {
    // Create a child process.
    pid_t child_pid = fork();

    // Check if the fork() call was successful.
    if (child_pid == -1) {
        perror("fork() failed");
        exit(1);
    }

    // The child process will execute the following code.
    if (child_pid == 0) {
        // Execute the "ls" command.
        execlp("ls", "ls", "-l", NULL);

        // If the execlp() call fails, print an error message and exit the child process.
        perror("execlp() failed");
        exit(1);
    }

    // The parent process will execute the following code.
    else {
        // Wait for the child process to finish executing.
        int status;
        wait(&status);

        // Check if the child process exited successfully.
        if (WIFEXITED(status)) {
            // Get the exit status of the child process.
            int exit_status = WEXITSTATUS(status);

            // Print the exit status of the child process.
            printf("The child process exited with status %d.\n", exit_status);
        }

        // If the child process did not exit successfully, print an error message.
        else {
            printf("The child process did not exit successfully.\n");
        }
    }

    // Exit the parent process.
    exit(0);
}