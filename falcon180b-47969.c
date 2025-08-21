//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAX_SIZE (1024)

int main() {
    int fd[2];
    pid_t child_pid;

    if (pipe(fd) == -1) {
        perror("pipe");
        return 1;
    }

    child_pid = fork();

    if (child_pid == -1) {
        perror("fork");
        return 1;
    } else if (child_pid == 0) {
        // Child process
        char buffer[MAX_SIZE];
        int bytes_read;

        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);

        while (1) {
            printf("Enter a message: ");
            fflush(stdout);

            bytes_read = read(STDIN_FILENO, buffer, MAX_SIZE);

            if (bytes_read <= 0) {
                break;
            }

            write(fd[1], buffer, bytes_read);
        }

        exit(0);
    } else {
        // Parent process
        char buffer[MAX_SIZE];
        int bytes_read;

        close(fd[1]);
        dup2(fd[0], STDIN_FILENO);
        close(fd[0]);

        while (1) {
            bytes_read = read(STDIN_FILENO, buffer, MAX_SIZE);

            if (bytes_read <= 0) {
                break;
            }

            printf("Received message: %s\n", buffer);
        }

        wait(NULL);
        exit(0);
    }
}