//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_COMMAND_SIZE 100
#define MAX_ARGS_SIZE 10
#define PROMPT "cyber_shell> "

void parse_input(char *input, char **args) {
    int position = 0;
    char *token;

    token = strtok(input, " \n");
    while (token != NULL) {
        args[position] = token;
        position++;

        if (position >= MAX_ARGS_SIZE) {
            fprintf(stderr, "cyber_shell: too many arguments\n");
            break;
        }

        token = strtok(NULL, " \n");
    }
    args[position] = NULL;
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    // Fork the process to create a new child process
    pid = fork();
    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("cyber_shell: command not found");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("cyber_shell: fork failed");
    } else {
        // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void shell_loop() {
    char input[MAX_INPUT_SIZE];
    char *args[MAX_ARGS_SIZE];
    
    while (1) {
        // Display the prompt and wait for user input
        printf(PROMPT);
        if (!fgets(input, sizeof(input), stdin)) {
            break; // Break on EOF (Ctrl+D)
        }
        
        // Ignore empty input
        if (input[0] == '\n') {
            continue;
        }

        parse_input(input, args);
        
        // Built-in commands
        if (strcmp(args[0], "exit") == 0) {
            printf("Exiting cyber_shell...\n");
            break;
        } else if (strcmp(args[0], "help") == 0) {
            printf("Cyber Shell Commands:\n");
            printf("  help       - Display this help message\n");
            printf("  exit       - Exit the Cyber Shell\n");
            printf("  [command]  - Execute a system command\n");
            continue;
        } 

        // Execute other commands
        execute_command(args);
    }
}

int main() {
    printf("Welcome to Cyber Shell - a shell forged in the neon-lit depths of the Mega City.\n");
    printf("Type 'help' for assistance or 'exit' to escape the neon nightmare.\n");
    
    // Start the shell loop
    shell_loop();
    
    return 0;
}