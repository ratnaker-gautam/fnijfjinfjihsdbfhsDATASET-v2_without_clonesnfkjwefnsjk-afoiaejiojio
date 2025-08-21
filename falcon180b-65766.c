//Falcon-180B DATASET v1.0 Category: System administration ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS 10

int main() {
    int i, j, k, status;
    pid_t pid;
    char input[MAX_COMMAND_LENGTH];
    char *args[MAX_ARGS];

    printf("Enter command: ");
    fgets(input, MAX_COMMAND_LENGTH, stdin);

    args[0] = strtok(input, " \t\n");

    for (i = 1; i < MAX_ARGS && args[i - 1]!= NULL; i++) {
        args[i] = strtok(NULL, " \t\n");
    }

    pid = fork();

    if (pid == 0) {
        for (i = 0; args[i]!= NULL; i++) {
            if (strcmp(args[i], ">") == 0) {
                j = i + 1;
                while (args[j]!= NULL && strcmp(args[j], " ")!= 0) {
                    j++;
                }
                args[j] = NULL;
                k = open(args[i + 1], O_CREAT | O_WRONLY | O_TRUNC, 0644);
                if (k == -1) {
                    printf("Error: Unable to create file.\n");
                    exit(1);
                }
                dup2(k, 1);
                close(k);
            }
        }

        execvp(args[0], args);
        printf("Error: Unable to execute command.\n");
        exit(1);
    } else if (pid < 0) {
        printf("Error: Unable to fork process.\n");
        exit(1);
    } else {
        waitpid(pid, &status, 0);
    }

    return 0;
}