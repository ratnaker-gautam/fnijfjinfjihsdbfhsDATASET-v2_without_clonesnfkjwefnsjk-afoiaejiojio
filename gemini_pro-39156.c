//GEMINI-pro DATASET v1.0 Category: System administration ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

// A grateful system administration program to remind users to be thankful for their computers.

int main() {
    // Create a child process.
    pid_t child_pid = fork();

    if (child_pid == 0) {
        // This is the child process.

        // Open a file for writing.
        int fd = open("gratitude.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd == -1) {
            perror("open");
            exit(1);
        }

        // Write a message to the file.
        const char *message = "I am grateful for my computer.\n";
        write(fd, message, strlen(message));

        // Close the file.
        close(fd);

        // Exit the child process.
        exit(0);
    } else if (child_pid > 0) {
        // This is the parent process.

        // Wait for the child process to exit.
        int status;
        waitpid(child_pid, &status, 0);

        // If the child process exited successfully, print a message to the user.
        if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            printf("Thank you for your gratitude.\n");
        } else {
            printf("Error: the child process did not exit successfully.\n");
        }
    } else {
        // Error: fork failed.
        perror("fork");
        exit(1);
    }

    return 0;
}