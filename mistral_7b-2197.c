//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <errno.h>

#define MAX_INPUT 100
#define MAX_OUTPUT 200

int main(void) {
    pid_t child_pid;
    int fd[2];
    char parent_input[MAX_INPUT];
    char child_output[MAX_OUTPUT];

    if (pipe(fd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    child_pid = fork();

    if (child_pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (child_pid > 0) { // Parent process
        close(fd[0]); // Close read end
        close(STDOUT_FILENO); // Redirect stdout to write end of pipe
        dup2(fd[1], STDOUT_FILENO);

        fgets(parent_input, MAX_INPUT, stdin); // Read input from user
        fputs(parent_input, stdout); // Send input to child process through pipe
        fflush(stdout);

        wait(NULL); // Wait for child process to finish
        close(fd[1]); // Close write end
    } else { // Child process
        close(fd[1]); // Close write end
        close(STDIN_FILENO); // Redirect stdin from read end of pipe
        dup2(fd[0], STDIN_FILENO);

        char child_input[MAX_INPUT];
        fgets(child_input, MAX_INPUT, stdin); // Read input from pipe

        // Process input and generate output
        strcpy(child_output, "Child received: ");
        strcat(child_output, child_input);

        printf("%s", child_output); // Send output to parent process through pipe
        fflush(stdout);

        exit(EXIT_SUCCESS);
    }

    return EXIT_SUCCESS;
}