//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_SIZE 100
#define READ_PIPE 0
#define WRITE_PIPE 1

int main(int argc, char *argv[]) {
    int fd[2];
    pid_t childpid;
    char input[MAX_SIZE];

    // Create pipe
    if (pipe(fd) == -1) {
        perror("Pipe Failed");
        exit(1);
    }

    // Fork process
    childpid = fork();

    // Check if child process
    if (childpid == 0) {
        // Close read end
        close(fd[READ_PIPE]);

        // Read from stdin and write to pipe
        while (fgets(input, MAX_SIZE, stdin)!= NULL) {
            write(fd[WRITE_PIPE], input, strlen(input));
        }

        // Close write end
        close(fd[WRITE_PIPE]);

        // Exit child process
        exit(0);
    }

    // Close write end
    close(fd[WRITE_PIPE]);

    // Read from pipe and write to stdout
    while (read(fd[READ_PIPE], input, MAX_SIZE)!= 0) {
        printf("%s", input);
    }

    // Close read end
    close(fd[READ_PIPE]);

    // Wait for child process to exit
    wait(NULL);

    return 0;
}