//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024

void paranoid_parent(int pipe_fd[2]) {
    char buffer[BUFFER_SIZE];
    close(pipe_fd[1]); // Close the write end of the pipe

    while (1) {
        ssize_t bytes_read = read(pipe_fd[0], buffer, BUFFER_SIZE);
        if (bytes_read > 0) {
            buffer[bytes_read] = '\0'; // Null-terminate the string
            printf("Parent: Received message from child: %s\n", buffer);
        } else if (bytes_read == 0) {
            // Child has closed the pipe, exit the loop
            printf("Parent: Child has exited.\n");
            break;
        } else {
            perror("Parent: Read error");
        }

        // Parent paranoia: Check if the child is still alive
        pid_t child_pid = waitpid(-1, NULL, WNOHANG);
        if (child_pid > 0) {
            printf("Parent: Child %d has died unexpectedly!\n", child_pid);
            break; // Exit if the child has terminated
        } else if (child_pid == 0) {
            printf("Parent: Child is still alive, just checking...\n");
        } else {
            perror("Parent: waitpid error");
        }

        sleep(1); // Check every second
    }
    close(pipe_fd[0]); // Close the read end of the pipe
    printf("Parent: Exiting...\n");
}

void child_process(int pipe_fd[2]) {
    close(pipe_fd[0]); // Close the read end of the pipe

    const char* messages[] = {
        "Hello from child - message 1",
        "Still alive - message 2",
        "Nearly finished - message 3",
        "Goodbye - message 4"
    };

    for (int i = 0; i < 4; i++) {
        write(pipe_fd[1], messages[i], strlen(messages[i]));
        printf("Child: Sent message: %s\n", messages[i]);
        sleep(rand() % 3 + 1); // Random delay between messages
    }

    close(pipe_fd[1]); // Close the write end of the pipe
    printf("Child: Finished sending messages, exiting...\n");
}

int main() {
    int pipe_fd[2];

    if (pipe(pipe_fd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // This is the child process
        child_process(pipe_fd);
        exit(EXIT_SUCCESS);
    } else {
        // This is the parent process
        paranoid_parent(pipe_fd);
    }

    return 0;
}