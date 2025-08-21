//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"
#define MAX_ARGUMENTS 100

// Function declarations
char **split_string(char *string);
int execute_command(char **arguments);
void print_prompt(char *username);
void initialize_shell();

int main() {
    initialize_shell();
    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';
        char **arguments = split_string(input);
        int status = execute_command(arguments);
        if (status == 1) {
            printf("Invalid command\n");
        } else if (status == 2) {
            printf("Command not found\n");
        }
    }
    return 0;
}

// Split a string into an array of strings
char **split_string(char *string) {
    int count = 0;
    char **arguments = malloc(MAX_ARGUMENTS * sizeof(char*));
    char *token = strtok(string, DELIM);
    while (token!= NULL) {
        arguments[count] = token;
        count++;
        if (count >= MAX_ARGUMENTS) {
            printf("Too many arguments\n");
            exit(1);
        }
        token = strtok(NULL, DELIM);
    }
    arguments[count] = NULL;
    return arguments;
}

// Execute a command
int execute_command(char **arguments) {
    if (arguments[0] == NULL) {
        return 1;
    }
    if (strcmp(arguments[0], "exit") == 0) {
        return 1;
    } else if (strcmp(arguments[0], "cd") == 0) {
        if (arguments[1] == NULL) {
            printf("No directory specified\n");
            return 1;
        }
        if (chdir(arguments[1])!= 0) {
            perror("chdir");
            return 1;
        }
        return 0;
    } else if (strcmp(arguments[0], "pwd") == 0) {
        char cwd[1024];
        if (getcwd(cwd, sizeof(cwd))!= NULL) {
            printf("%s\n", cwd);
        } else {
            perror("getcwd");
        }
        return 0;
    } else {
        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            return 1;
        } else if (pid == 0) {
            if (execvp(arguments[0], arguments) == -1) {
                perror("execvp");
                return 1;
            }
        } else {
            waitpid(pid, NULL, 0);
        }
        return 0;
    }
}

// Print the shell prompt
void print_prompt(char *username) {
    printf("%s@%s:%s$ ", username, getenv("HOSTNAME"), getcwd(NULL, 0));
}

// Initialize the shell
void initialize_shell() {
    char *username = getenv("USER");
    if (username == NULL) {
        username = "user";
    }
    printf("Welcome to the Claude Shannon Shell, %s!\n", username);
}