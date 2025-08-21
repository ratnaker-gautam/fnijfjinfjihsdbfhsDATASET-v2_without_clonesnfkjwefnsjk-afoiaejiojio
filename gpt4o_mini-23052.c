//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LENGTH 1024
#define MAX_ARG_LENGTH 100
#define MAX_ARGUMENTS 100

void execute_command(char **args);
void parse_command(char *cmd, char **args);
int is_builtin_command(char **args);
void change_directory(char **args);
void print_help();

int main() {
    char command[MAX_CMD_LENGTH];
    char *args[MAX_ARGUMENTS];
    
    while (1) {
        printf("ScientificShell> ");
        if (fgets(command, MAX_CMD_LENGTH, stdin) == NULL) {
            perror("fgets error");
            continue;
        }

        // Remove trailing newline
        command[strcspn(command, "\n")] = 0;

        // Check for exit command
        if (strcmp(command, "exit") == 0) {
            break;
        }

        parse_command(command, args);

        // Check for built-in commands
        if (is_builtin_command(args)) {
            continue;
        }

        // Execute external command
        execute_command(args);
    }
    
    return 0;
}

void execute_command(char **args) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork error");
        return;
    }

    if (pid == 0) {
        // In child process
        if (execvp(args[0], args) == -1) {
            perror("Execution error");
        }
        exit(EXIT_FAILURE);
    } 
    else {
        // In parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

void parse_command(char *cmd, char **args) {
    int i = 0;
    char *token = strtok(cmd, " ");
    
    while (token != NULL && i < MAX_ARGUMENTS - 1) {
        args[i++] = token;
        token = strtok(NULL, " ");
    }
    args[i] = NULL; // Null-terminate the arguments array
}

int is_builtin_command(char **args) {
    if (strcmp(args[0], "cd") == 0) {
        change_directory(args);
        return 1;
    }
    if (strcmp(args[0], "help") == 0) {
        print_help();
        return 1;
    }
    return 0;
}

void change_directory(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "cd: missing argument\n");
    } else {
        if (chdir(args[1]) != 0) {
            perror("cd error");
        }
    }
}

void print_help() {
    printf("ScientificShell Commands:\n");
    printf("  cd <directory>   Change the current directory to <directory>\n");
    printf("  help             Display this help message\n");
    printf("  exit             Terminate the shell\n");
    printf("  <command>       Execute a command\n");
}