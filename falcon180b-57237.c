//Falcon-180B DATASET v1.0 Category: System administration ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10

int launch_shell(void);
int execute_command(char **args);
int launch_command(char *command);
void print_help(void);

int main(int argc, char *argv[]) {
    char input[MAX_COMMAND_LENGTH];
    char *args[MAX_ARGUMENTS];
    int status;

    printf("Welcome to the Brave Shell!\n");
    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        args[0] = strtok(input, " ");
        int i = 1;
        while (args[i] = strtok(NULL, " ")) {
            i++;
            if (i >= MAX_ARGUMENTS) {
                printf("Error: Too many arguments.\n");
                continue;
            }
        }
        status = launch_command(args[0]);
        if (status == -1) {
            printf("Error: Command not found.\n");
        } else if (status == 127) {
            printf("Error: Permission denied.\n");
        }
    }

    return 0;
}

int launch_shell(void) {
    char *args[3];
    args[0] = "/bin/bash";
    args[1] = NULL;
    return execute_command(args);
}

int execute_command(char **args) {
    pid_t pid;
    int status;

    pid = fork();
    if (pid == -1) {
        perror("fork");
        return -1;
    } else if (pid == 0) {
        if (execvp(args[0], args) == -1) {
            perror("execvp");
            exit(127);
        }
    } else {
        waitpid(pid, &status, 0);
        return status;
    }
}

int launch_command(char *command) {
    char *args[3];
    args[0] = command;
    args[1] = NULL;
    return execute_command(args);
}

void print_help(void) {
    printf("Commands:\n");
    printf("shell - Launch a shell\n");
    printf("help - Print this help message\n");
    printf("exit - Exit the shell\n");
}