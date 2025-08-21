//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_CMD_LENGTH 1024
#define MAX_ARGS 100

void print_welcome_message() {
    printf("************************************\n");
    printf("   Welcome to the Wacky Shell!\n");
    printf("       A place for your commands!\n");
    printf("************************************\n");
}

void parse_command(char *cmd, char **args) {
    char *token = strtok(cmd, " \n");
    int index = 0;

    while (token != NULL) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    args[index] = NULL; // Null-terminate the array of arguments
}

void execute_command(char **args) {
    if (execvp(args[0], args) == -1) {
        perror("Wacky Shell");
    }
}

void handle_builtin_commands(char **args) {
    if (strcmp(args[0], "exit") == 0) {
        printf("Goodbye from the Wacky Shell! Until next time!\n");
        exit(0);
    } 
    // You can add more built-in commands here, such as `cd`, `help`, etc.
    else {
        printf("Wacky Shell: Unknown command '%s'\n", args[0]);
    }
}

int main() {
    char cmd[MAX_CMD_LENGTH];
    char *args[MAX_ARGS];
    pid_t pid;
    
    print_welcome_message();

    while (1) {
        printf("Wacky Shell >>> "); // Custom prompt
        fflush(stdout); // Flush stdout to make sure the prompt is printed
        
        // Get user input
        if (fgets(cmd, sizeof(cmd), stdin) == NULL) {
            perror("Wacky Shell");
            continue;
        }

        parse_command(cmd, args);
        
        // Check for built-in commands
        if (args[0] != NULL) {
            if (strcmp(args[0], "exit") == 0) {
                handle_builtin_commands(args);
            }

            // Fork a child process to run the user command
            pid = fork();
            if (pid < 0) {
                perror("Wacky Shell");
                continue; // Fork failed
            } 
            else if (pid == 0) {
                // In child process
                execute_command(args);
                exit(0); // Exit child process
            } 
            else {
                // In parent process
                wait(NULL); // Wait for child process to finish
            }
        }
    }

    return 0;
}