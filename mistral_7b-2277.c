//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <time.h>

#define PIPE_SIZE 1024

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    int fd[2], status;
    pid_t pid;
    char buffer[PIPE_SIZE];
    int i;

    if (pipe(fd) < 0)
        die("pipe failed");

    pid = fork();

    if (pid < 0) {
        die("fork failed");
    } else if (pid > 0) { // Parent process
        close(fd[0]);
        for (i = 0; i < 5; i++) {
            usleep(rand() % 1000000);
            sprintf(buffer, "%d\n", rand() % 100);
            write(fd[1], buffer, strlen(buffer) + 1);
            printf("Produced number: %s", buffer);
        }
        close(fd[1]);
        wait(&status);
    } else { // Child process
        close(fd[1]);
        while (read(fd[0], buffer, PIPE_SIZE) > 0) {
            printf("Received number: %s", buffer);
            // Process the number here
            int num = atoi(strtok(buffer, "\n"));
            num *= num;
            printf("Square of received number: %d\n", num);
        }
        close(fd[0]);
    }

    return EXIT_SUCCESS;
}