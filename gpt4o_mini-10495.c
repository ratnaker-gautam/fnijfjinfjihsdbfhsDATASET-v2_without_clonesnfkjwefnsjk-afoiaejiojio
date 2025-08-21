//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARG_SIZE 100
#define TOKEN_DELIMITERS " \t\n"

void execute_command(char **args);
void parse_input(char *input, char **args);
void start_shell();

int main() {
    start_shell();
    return 0;
}

void start_shell() {
    char input[MAX_INPUT_SIZE];
    char *args[MAX_ARG_SIZE];
    int status;

    do {
        printf("simple_shell> ");
        if (fgets(input, MAX_INPUT_SIZE, stdin) == NULL) {
            perror("fgets failed");
            continue;
        }

        parse_input(input, args);
        
        if (args[0] == NULL) {
            continue; // No command entered
        }

        execute_command(args);
        
    } while (1);
}

void parse_input(char *input, char **args) {
    char *token;
    int position = 0;

    token = strtok(input, TOKEN_DELIMITERS);
    while (token != NULL) {
        args[position] = token;
        position++;

        if (position >= MAX_ARG_SIZE) {
            fprintf(stderr, "shell: too many arguments\n");
            return;
        }
        token = strtok(NULL, TOKEN_DELIMITERS);
    }
    args[position] = NULL; // NULL-terminate the args array
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    if (strcmp(args[0], "exit") == 0) {
        // Exit the shell
        exit(EXIT_SUCCESS);
    }

    if ((pid = fork()) == -1) {
        perror("fork failed");
        return;
    }

    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("shell: execution error");
        }
        exit(EXIT_FAILURE);
    } else {
        // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void list_commands() {
    printf("Built-in commands:\n");
    printf("1. exit  - Exits the shell\n");
    printf("More features can be added here...\n");
}

void help() {
    printf("Welcome to Simple Shell! Here are some commands you can try:\n");
    list_commands();
}

void execute_special_command(char **args) {
    if (strcmp(args[0], "help") == 0) {
        help();
    } else {
        execute_command(args);
    }
}

void read_and_execute() {
    char input[MAX_INPUT_SIZE];
    char *args[MAX_ARG_SIZE];

    printf("simple_shell> ");
    if (fgets(input, MAX_INPUT_SIZE, stdin) == NULL) {
        perror("fgets failed");
        return;
    }
    
    parse_input(input, args);
    execute_special_command(args);
}

void loop() {
    while (1) {
        read_and_execute();
    }
}