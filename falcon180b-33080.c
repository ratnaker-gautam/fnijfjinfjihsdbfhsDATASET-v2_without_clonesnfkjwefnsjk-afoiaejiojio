//Falcon-180B DATASET v1.0 Category: System administration ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>

int main() {
    pid_t childpid;
    int status;
    int pipefd[2];
    char *filename = "example.txt";

    // Create pipe for communication between parent and child
    if (pipe(pipefd) == -1) {
        perror("Pipe");
        exit(1);
    }

    // Fork a child process
    childpid = fork();

    // Check if child process was created successfully
    if (childpid < 0) {
        perror("Fork");
        exit(1);
    } else if (childpid == 0) {
        // Child process
        close(pipefd[0]); // Close reading end of pipe
        dup2(pipefd[1], STDOUT_FILENO); // Duplicate writing end of pipe to stdout
        close(pipefd[1]); // Close writing end of pipe
        execlp("cat", "cat", filename, NULL); // Execute cat command with filename as argument
        perror("Execlp");
        exit(1);
    } else {
        // Parent process
        close(pipefd[1]); // Close writing end of pipe
        char buffer[1024];
        while (read(pipefd[0], buffer, sizeof(buffer)) > 0) {
            // Read data from pipe and write to stdout
            write(STDOUT_FILENO, buffer, strlen(buffer));
        }
        close(pipefd[0]); // Close reading end of pipe
        waitpid(childpid, &status, 0); // Wait for child process to finish
    }

    return 0;
}