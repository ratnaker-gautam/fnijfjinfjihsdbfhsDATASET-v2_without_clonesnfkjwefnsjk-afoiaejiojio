//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 256
#define DELIM " \t\r\n\a"

char **split_command(char *command);
pid_t fork();
int execute_command(char **arguments);
void print_prompt(char *prompt);

int main() {
    char input[MAX_COMMAND_LENGTH];
    while (1) {
        print_prompt("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        char *command = strtok(input, DELIM);
        if (command == NULL) continue;
        char **arguments = split_command(command);
        pid_t child_pid = fork();
        if (child_pid == 0) {
            execute_command(arguments);
            exit(0);
        } else {
            int status;
            waitpid(child_pid, &status, 0);
        }
    }
    return 0;
}

char **split_command(char *command) {
    char **arguments = malloc(MAX_ARGUMENTS * sizeof(char*));
    int argc = 0;
    char *token = strtok(command, DELIM);
    while (token!= NULL && argc < MAX_ARGUMENTS) {
        arguments[argc] = token;
        argc++;
        token = strtok(NULL, DELIM);
    }
    arguments[argc] = NULL;
    return arguments;
}

pid_t fork() {
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    }
    return pid;
}

int execute_command(char **arguments) {
    if (arguments[0] == NULL) return 1;
    pid_t pid = fork();
    if (pid == 0) {
        if (execvp(arguments[0], arguments) == -1) {
            perror("execvp");
            exit(1);
        }
    } else {
        int status;
        waitpid(pid, &status, 0);
    }
    return 0;
}

void print_prompt(char *prompt) {
    printf("%s", prompt);
    fflush(stdout);
}