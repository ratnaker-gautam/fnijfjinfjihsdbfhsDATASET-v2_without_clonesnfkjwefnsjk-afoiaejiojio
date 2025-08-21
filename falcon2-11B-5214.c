//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    int child_pid, parent_pid;
    int read_pipe[2], write_pipe[2];
    char buffer[1024];

    // Fork the parent process
    if ((parent_pid = fork()) < 0) {
        perror("Fork error");
        exit(1);
    }

    // Parent process
    if (parent_pid == 0) {
        // Close the read end of the pipe so the child cannot read from it
        close(read_pipe[0]);

        // Spawn the child process
        if ((child_pid = fork()) < 0) {
            perror("Fork error");
            exit(1);
        }

        // Child process
        if (child_pid == 0) {
            // Close the write end of the pipe so the parent cannot write to it
            close(write_pipe[1]);

            // Send a message to the parent process through the pipe
            write(write_pipe[0], "Hello from child", 16);

            // Exit the child process
            exit(0);
        } else {
            // Parent process
            while (read(read_pipe[1], buffer, sizeof(buffer)) > 0) {
                printf("%s\n", buffer);
            }

            // Close the pipes
            close(read_pipe[1]);
            close(write_pipe[0]);

            // Wait for the child process to exit
            wait(NULL);

            // Exit the parent process
            exit(0);
        }
    } else {
        // Parent process
        while (read(read_pipe[0], buffer, sizeof(buffer)) > 0) {
            printf("%s\n", buffer);
        }

        // Close the pipes
        close(read_pipe[0]);
        close(write_pipe[1]);

        // Wait for the child process to exit
        wait(NULL);

        // Exit the parent process
        exit(0);
    }
}