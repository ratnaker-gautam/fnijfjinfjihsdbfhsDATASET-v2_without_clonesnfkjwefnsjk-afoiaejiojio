//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: random
/* This program demonstrates a simple example of interprocess communication
   between a parent process and its child process using pipes.
   The parent process writes a string into the pipe, which is then read by
   the child process and printed to the standard output. */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define SIZE 100

int main() {
    char input_string[SIZE];
    pid_t child_pid;
    int fd[2];

    /* Create pipe */
    if (pipe(fd) == -1) {
        perror("Pipe Failed");
        exit(1);
    }

    printf("Enter a string: ");
    fgets(input_string, SIZE, stdin);
    input_string[strcspn(input_string, "\n")] = '\0';

    /* Fork a child process */
    child_pid = fork();

    if (child_pid < 0) { /* Error occurred */
        perror("Fork Failed");
        exit(1);
    } else if (child_pid > 0) { /* Parent process */
        /* Close reading end of the pipe */
        close(fd[0]);

        /* Write input string into the pipe */
        write(fd[1], input_string, strlen(input_string)+1);

        /* Close writing end of the pipe */
        close(fd[1]);

        wait(NULL);
    } else { /* Child process */
        /* Close writing end of the pipe */
        close(fd[1]);

        /* Read string from the pipe */
        char received_string[SIZE];
        read(fd[0], received_string, SIZE);

        printf("Received string: %s\n", received_string);

        /* Close reading end of the pipe */
        close(fd[0]);

        exit(0);
    }

    return 0;
}