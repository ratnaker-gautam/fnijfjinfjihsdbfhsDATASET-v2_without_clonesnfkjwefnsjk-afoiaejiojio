//GEMINI-pro DATASET v1.0 Category: System administration ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// A pipe is a unidirectional data channel that can be used for inter-process communication.
int pipefd[2];

// A fork creates a new process and returns the PID of the child process.
int childpid;

// The parent process closes its read end of the pipe and writes the suspect string to the pipe.
void parent_process() {
    close(pipefd[0]);  // Close read end
    char *suspect = "Moriarty";
    write(pipefd[1], suspect, strlen(suspect) + 1);  // Write to pipe
    printf("Sherlock: The prime suspect is %s.\n", suspect);
}

// The child process closes its write end of the pipe and reads the suspect string from the pipe.
void child_process() {
    close(pipefd[1]);  // Close write end
    char suspect[256];
    read(pipefd[0], suspect, sizeof(suspect));  // Read from pipe
    printf("Watson: The suspect is %s.\n", suspect);
}

int main() {
    // Create a pipe for communication between parent and child.
    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    // Create a child process.
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    // Child process.
    if (pid == 0) {
        child_process();
        exit(EXIT_SUCCESS);
    }

    // Parent process.
    parent_process();

    // Parent waits for child to finish and closes the write end of the pipe.
    waitpid(pid, NULL, 0);
    close(pipefd[1]);
    printf("Sherlock: Case closed.\n");
    return EXIT_SUCCESS;
}