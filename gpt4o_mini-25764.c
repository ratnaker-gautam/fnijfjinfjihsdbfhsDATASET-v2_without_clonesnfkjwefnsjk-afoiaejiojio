//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 100

void execute_command(char **args) {
    pid_t pid = fork();
    
    if (pid == -1) {
        perror("Fork failed");
        return;
    } else if (pid == 0) {
        // Child process
        if (execvp(args[0], args) < 0) {
            perror("Execution failed");
            exit(EXIT_FAILURE);
        }
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

void parse_input(char *input, char **args) {
    char *token = strtok(input, " \n");
    int index = 0;
    
    while (token != NULL) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    args[index] = NULL;  // Null-terminate the argument list
}

void change_directory(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "cd: missing argument\n");
    } else if (chdir(args[1]) != 0) {
        perror("cd failed");
    }
}

void print_prompt() {
    char cwd[MAX_CMD_LEN];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("%s> ", cwd);
    } else {
        perror("getcwd failed");
    }
}

int main() {
    char input[MAX_CMD_LEN];
    char *args[MAX_ARGS];
    const char *exit_cmd = "exit";
    
    while (1) {
        print_prompt();
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;  // End of input (e.g., Ctrl+D)
        }

        parse_input(input, args);
        
        if (args[0] == NULL) {
            continue;  // Empty command
        }
        
        // Built-in command for changing directory
        if (strcmp(args[0], "cd") == 0) {
            change_directory(args);
            continue;
        }
        
        if (strcmp(args[0], exit_cmd) == 0) {
            break;  // Exit the shell
        }

        execute_command(args);
    }

    printf("Exiting shell...\n");
    return 0;
}