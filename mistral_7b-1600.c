//MISTRAL-7B DATASET v1.0 Category: Client Server Application ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define PIPE_NAME "my_pipe"

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    int fd[2];
    char *message;
    pid_t pid;

    if (pipe(fd) == -1) {
        error("pipe");
    }

    pid = fork();

    if (pid < 0) {
        error("fork");
    } else if (pid > 0) { // Server
        close(fd[0]);
        char buffer[100];

        while (1) {
            memset(buffer, 0, sizeof(buffer));
            read(fd[1], buffer, sizeof(buffer));
            printf("Received message: %s\n", buffer);
            // Process message here
            // ...
            memset(buffer, 0, sizeof(buffer));
            fgets(buffer, sizeof(buffer), stdin);
            write(fd[1], buffer, strlen(buffer) + 1);
        }
    } else { // Client
        close(fd[1]);

        message = "Hello from client!";
        write(fd[0], message, strlen(message) + 1);
        printf("Sent message: %s\n", message);

        char buffer[100];
        while (1) {
            memset(buffer, 0, sizeof(buffer));
            read(fd[0], buffer, sizeof(buffer));
            printf("Received message: %s\n", buffer);
            // Process message here
            // ...
            memset(buffer, 0, sizeof(buffer));
            fgets(buffer, sizeof(buffer), stdin);
            write(fd[0], buffer, strlen(buffer) + 1);
        }
    }

    close(fd[0]);
    close(fd[1]);

    return 0;
}