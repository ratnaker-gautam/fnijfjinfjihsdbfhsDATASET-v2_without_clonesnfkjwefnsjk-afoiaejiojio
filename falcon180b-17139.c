//Falcon-180B DATASET v1.0 Category: System administration ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 1024

void exec_cmd(char *cmd) {
    pid_t pid;
    int status;

    pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    }
    else if (pid == 0) {
        if (execlp(cmd, cmd, NULL) == -1) {
            perror(cmd);
            exit(1);
        }
    }
    else {
        waitpid(pid, &status, 0);
    }
}

int main() {
    char input[BUFFER_SIZE];

    while (1) {
        printf("Enter command: ");
        fgets(input, BUFFER_SIZE, stdin);

        char *token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "exit") == 0) {
            break;
        }

        exec_cmd(input);
    }

    return 0;
}