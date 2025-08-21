//Falcon-180B DATASET v1.0 Category: System administration ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024

typedef struct {
    char *command;
    pid_t pid;
    int status;
} process_t;

void execute_command(char *command) {
    pid_t pid = fork();

    if (pid == -1) {
        fprintf(stderr, "Fork failed\n");
        exit(1);
    } else if (pid == 0) {
        execlp(command, command, NULL);
        fprintf(stderr, "Execlp failed\n");
        exit(1);
    } else {
        int status;
        waitpid(pid, &status, 0);
    }
}

void handle_input(char *input, process_t *process) {
    char *token = strtok(input, " ");

    while (token!= NULL) {
        if (strcmp(token, "cd") == 0) {
            char *dir = strtok(NULL, " ");
            if (chdir(dir)!= 0) {
                fprintf(stderr, "Error changing directory\n");
            }
        } else if (strcmp(token, "pwd") == 0) {
            char cwd[1024];
            if (getcwd(cwd, sizeof(cwd))!= NULL) {
                printf("%s\n", cwd);
            } else {
                fprintf(stderr, "Error getting current working directory\n");
            }
        } else if (strcmp(token, "exit") == 0) {
            exit(0);
        } else {
            execute_command(token);
        }

        token = strtok(NULL, " ");
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    process_t process;

    printf("Welcome to the shell!\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        handle_input(input, &process);

        memset(&process, 0, sizeof(process));
    }

    return 0;
}