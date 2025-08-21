//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_ARGS 10
#define MAX_LINE_LEN 1024

// Custom shell commands
typedef enum {
    CMD_EXIT,
    CMD_CD,
    CMD_LS,
    CMD_HELP
} ShellCommand;

// Custom shell function prototypes
void shell_loop();
void execute_command(char **args);
int parse_command(char *line, char **args);
void print_help();

int main() {
    shell_loop();
    return 0;
}

// Main shell loop
void shell_loop() {
    char line[MAX_LINE_LEN];
    char *args[MAX_ARGS];
    
    while (1) {
        printf("myshell> ");
        fgets(line, MAX_LINE_LEN, stdin);
        
        if (parse_command(line, args) == -1) {
            fprintf(stderr, "Error parsing command.\n");
            continue;
        }
        
        execute_command(args);
    }
}

// Parse the user input into command and arguments
int parse_command(char *line, char **args) {
    int argc = 0;
    char *token;
    
    token = strtok(line, " \n");
    while (token != NULL) {
        args[argc++] = token;
        token = strtok(NULL, " \n");
    }
    
    args[argc] = NULL;
    
    return argc;
}

// Execute the specified command
void execute_command(char **args) {
    if (strcmp(args[0], "exit") == 0) {
        printf("Exiting shell.\n");
        exit(0);
    } else if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            fprintf(stderr, "cd: missing operand\n");
            return;
        }
        
        if (chdir(args[1]) == -1) {
            perror("cd");
            return;
        }
    } else if (strcmp(args[0], "ls") == 0) {
        system("ls -l");
    } else if (strcmp(args[0], "help") == 0) {
        print_help();
    } else {
        fprintf(stderr, "Unknown command: %s\n", args[0]);
    }
}

// Print help message
void print_help() {
    printf("\nAvailable commands:\n");
    printf("  exit       Exits the shell.\n");
    printf("  cd         Change the current working directory.\n");
    printf("  ls         List files in the current directory.\n");
    printf("  help       Print this help message.\n\n");
}