//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <string.h>

#define BUFFER_SIZE 100

int main() {
    int fd[2];
    pid_t child_pid;
    char buffer[BUFFER_SIZE];

    if (pipe(fd) == -1) {
        printf("Pipe creation failed.\n");
        exit(1);
    }

    child_pid = fork();

    if (child_pid == -1) {
        printf("Fork failed.\n");
        exit(1);
    } else if (child_pid == 0) {
        close(fd[0]);

        while (1) {
            printf("Enter a message: ");
            fgets(buffer, BUFFER_SIZE, stdin);

            write(fd[1], buffer, strlen(buffer));
        }

        close(fd[1]);
        exit(0);
    } else {
        close(fd[1]);

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);

            read(fd[0], buffer, BUFFER_SIZE);

            printf("Received message: %s\n", buffer);
        }

        close(fd[0]);
        wait(NULL);
        exit(0);
    }

    return 0;
}