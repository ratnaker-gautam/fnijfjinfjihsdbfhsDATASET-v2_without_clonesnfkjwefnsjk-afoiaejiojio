//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

#define PIPE_SIZE 1024

typedef struct {
    int pid;
    char message[PIPE_SIZE];
} Message;

void handler(int sig) {
    printf("Received signal: %d\n", sig);
}

int main() {
    pid_t pid;
    int fd[2];
    int status;
    Message msg;
    int bytes_read;

    // Initialize pipe
    if (pipe(fd) < 0) {
        perror("pipe failed");
        exit(EXIT_FAILURE);
    }

    // Create child process p2
    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(EXIT_FAILURE);
    } else if (pid > 0) { // Parent process p1
        close(fd[0]); // Close reading end of pipe in parent

        // Set up signal handler
        signal(SIGIO, handler);

        printf("Parent process writing message to pipe...\n");
        memset(&msg, 0, sizeof(msg));
        strcpy(msg.message, "Hello, Child!");
        write(fd[1], &msg, sizeof(msg));
        close(fd[1]);

        printf("Parent process terminating...\n");
        pause(); // Wait for child to signal when done

        waitpid(pid, &status, 0);
        printf("Parent process exited, status: %d\n", WEXITSTATUS(status));
    } else { // Child process p2
        close(fd[1]); // Close writing end of pipe in child

        // Set up signal handler
        signal(SIGIO, handler);

        printf("Child process waiting for message...\n");

        while (1) {
            bytes_read = read(fd[0], &msg, sizeof(msg));
            if (bytes_read <= 0) {
                // Error or end of pipe, exit
                exit(EXIT_FAILURE);
            }

            printf("Child process received message: %s\n", msg.message);

            // Signal parent that message has been read
            kill(getppid(), SIGIO);
            pause(); // Wait for next message
        }
    }

    return 0;
}