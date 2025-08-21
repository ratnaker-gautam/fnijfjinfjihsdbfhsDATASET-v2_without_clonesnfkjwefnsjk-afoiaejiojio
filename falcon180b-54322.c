//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#define MAX_SIZE 1024

void error_handling(char *message) {
    fprintf(stderr, "Error: %s\n", message);
    exit(1);
}

int main(int argc, char *argv[]) {
    int pipefd[2];
    pid_t childpid;
    char input_buffer[MAX_SIZE];
    char output_buffer[MAX_SIZE];

    if (pipe(pipefd) == -1) {
        error_handling("Pipe failed");
    }

    childpid = fork();

    if (childpid == -1) {
        error_handling("Fork failed");
    } else if (childpid == 0) {
        // Child process
        close(pipefd[0]); // Close reading end of pipe

        while (fgets(input_buffer, MAX_SIZE, stdin)!= NULL) {
            strcat(input_buffer, "\n");
            write(pipefd[1], input_buffer, strlen(input_buffer));
            memset(input_buffer, 0, MAX_SIZE);
        }

        close(pipefd[1]); // Close writing end of pipe
        exit(0);
    } else {
        // Parent process
        close(pipefd[1]); // Close writing end of pipe

        while (read(pipefd[0], output_buffer, MAX_SIZE) > 0) {
            output_buffer[strcspn(output_buffer, "\n")] = '\0';
            printf("%s", output_buffer);
            memset(output_buffer, 0, MAX_SIZE);
        }

        close(pipefd[0]); // Close reading end of pipe
        wait(NULL); // Wait for child to exit
        exit(0);
    }

    return 0;
}