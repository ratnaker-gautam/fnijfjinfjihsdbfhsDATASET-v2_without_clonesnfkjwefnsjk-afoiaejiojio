//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARG_LENGTH 100
#define MAX_NUM_ARGS 100

void execute_command(char** args);
void parse_command(char* command, char** args);
int is_builtin_command(char* command);
void execute_builtin_command(char** args);
void print_prompt();

int main() {
    char command[MAX_COMMAND_LENGTH];
    char* args[MAX_NUM_ARGS];

    while (1) {
        print_prompt();

        if (fgets(command, sizeof(command), stdin) == NULL) {
            break; // Exit on EOF
        }

        // Remove newline character from the command
        command[strcspn(command, "\n")] = 0;

        parse_command(command, args);

        if (args[0] == NULL) {
            continue; // No command entered
        }

        if (is_builtin_command(args[0])) {
            execute_builtin_command(args);
        } else {
            execute_command(args);
        }
    }

    return 0;
}

void print_prompt() {
    printf("simple-shell> ");
    fflush(stdout);
}

void parse_command(char* command, char** args) {
    int i = 0;
    char* token = strtok(command, " ");

    while (token != NULL && i < MAX_NUM_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, " ");
    }
    args[i] = NULL; // Null-terminate the array of arguments
}

int is_builtin_command(char* command) {
    return strcmp(command, "exit") == 0 || strcmp(command, "cd") == 0;
}

void execute_builtin_command(char** args) {
    if (strcmp(args[0], "exit") == 0) {
        printf("Exiting the shell.\n");
        exit(0);
    } else if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            fprintf(stderr, "cd: missing argument\n");
        } else if (chdir(args[1]) != 0) {
            perror("cd");
        }
    }
}

void execute_command(char** args) {
    pid_t pid = fork();
    
    if (pid == 0) { // Child process
        if (execvp(args[0], args) < 0) {
            perror("exec");
        }
        exit(1); // Exit child if exec fails
    } else if (pid < 0) {
        perror("fork");
    } else { // Parent process
        int status;
        waitpid(pid, &status, 0); // Wait for the child process to complete
    }
}