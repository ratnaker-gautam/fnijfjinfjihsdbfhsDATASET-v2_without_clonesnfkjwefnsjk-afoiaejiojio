//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_SIZE 1024
#define READ_END 0
#define WRITE_END 1
#define TRUE 1
#define FALSE 0

int main() {
    int fd[2];
    pid_t pid;

    if (pipe(fd) == -1) {
        fprintf(stderr, "Pipe failed");
        return 1;
    }

    pid = fork();

    if (pid < 0) {
        fprintf(stderr, "Fork Failed");
        return 1;
    } else if (pid > 0) {
        close(fd[READ_END]);
        write(fd[WRITE_END], "Hello from parent!", strlen("Hello from parent!") + 1);
        close(fd[WRITE_END]);
        wait(NULL);
    } else {
        close(fd[WRITE_END]);
        char buffer[MAX_SIZE];
        int n;

        while(TRUE) {
            n = read(fd[READ_END], buffer, MAX_SIZE);

            if(n <= 0) {
                fprintf(stderr, "No data received");
                break;
            }

            buffer[n] = '\0';
            printf("Received message: %s", buffer);
        }

        close(fd[READ_END]);
        exit(0);
    }

    return 0;
}