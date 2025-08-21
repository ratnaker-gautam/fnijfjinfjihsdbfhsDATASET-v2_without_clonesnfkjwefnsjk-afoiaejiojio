//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <wait.h>
#include <signal.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARGS 128

void handle_signal(int sig) {
    if (sig == SIGINT) {
        printf("\nCaught SIGINT. Use exit to quit the shell.\n");
    }
}

void parse_input(char* input, char** args) {
    char* token = strtok(input, " \n");
    int index = 0;
    while (token != NULL) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    args[index] = NULL;
}

int execute_command(char** args) {
    pid_t pid = fork();
    
    if (pid == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("Error executing command");
            exit(EXIT_FAILURE);
        }
    } else if (pid < 0) {
        perror("Fork failed");
        return -1;
    } else { // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
    return 0;
}

void print_prompt() {
    char cwd[MAX_INPUT_SIZE];
    getcwd(cwd, sizeof(cwd));
    printf("%s$ ", cwd);
}

int main() {
    char input[MAX_INPUT_SIZE];
    char* args[MAX_ARGS];
    
    // Set up signal handler
    signal(SIGINT, handle_signal);
    
    while (1) {
        print_prompt();
        if (!fgets(input, sizeof(input), stdin)) {
            printf("\nExiting shell...\n");
            break;
        }
        
        if (strcmp(input, "exit\n") == 0) {
            printf("Exiting shell...\n");
            break;
        }

        parse_input(input, args);
        
        if (args[0] == NULL) {
            continue; // Empty input
        }

        if (strcmp(args[0], "cd") == 0) {
            if (args[1] == NULL) {
                fprintf(stderr, "cd: missing argument\n");
            } else {
                if (chdir(args[1]) != 0) {
                    perror("cd failed");
                }
            }
            continue;
        }

        execute_command(args);
    }

    return 0;
}