//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LENGTH 1024
#define MAX_ARGS 64

struct command {
    char *name;
    char *args[MAX_ARGS];
};

int main(void) {
    char *cmd_name;
    char *cmd_args[MAX_ARGS];
    int i;

    while (1) {
        printf("$ ");
        fgets(cmd_name, MAX_CMD_LENGTH, stdin);
        cmd_name[strcspn(cmd_name, "\n")] = 0;

        for (i = 0; i < MAX_ARGS; i++) {
            cmd_args[i] = NULL;
        }

        // Tokenize the command name and args
        tokenize(cmd_name, cmd_args);

        // Check if the command is valid
        if (valid_command(cmd_name, cmd_args)) {
            // Execute the command
            execute_command(cmd_name, cmd_args);
        } else {
            printf("Invalid command. Try again.\n");
        }
    }

    return 0;
}

// Tokenize the command name and args
void tokenize(char *cmd_name, char **cmd_args) {
    char *token;
    int i = 0;

    while ((token = strtok(cmd_name, " \t")) != NULL) {
        cmd_args[i] = token;
        i++;
    }
}

// Check if the command is valid
int valid_command(char *cmd_name, char **cmd_args) {
    if (strcmp(cmd_name, "ls") == 0 ||
        strcmp(cmd_name, "cd") == 0 ||
        strcmp(cmd_name, "mkdir") == 0 ||
        strcmp(cmd_name, "rmdir") == 0 ||
        strcmp(cmd_name, "touch") == 0 ||
        strcmp(cmd_name, "echo") == 0) {
        return 1;
    } else {
        return 0;
    }
}

// Execute the command
void execute_command(char *cmd_name, char **cmd_args) {
    int status;
    pid_t pid;

    if (cmd_name[0] == 'ls') {
        // List the files and directories in the current directory
        pid = fork();
        if (pid == 0) {
            // Child process
            exec("ls", cmd_args);
        } else {
            // Parent process
            wait(&status);
        }
    } else if (cmd_name[0] == 'cd') {
        // Change the current directory
        pid = fork();
        if (pid == 0) {
            // Child process
            exec("cd", cmd_args);
        } else {
            // Parent process
            wait(&status);
        }
    } else if (cmd_name[0] == 'mkdir') {
        // Create a new directory
        pid = fork();
        if (pid == 0) {
            // Child process
            exec("mkdir", cmd_args);
        } else {
            // Parent process
            wait(&status);
        }
    } else if (cmd_name[0] == 'rmdir') {
        // Remove a directory
        pid = fork();
        if (pid == 0) {
            // Child process
            exec("rmdir", cmd_args);
        } else {
            // Parent process
            wait(&status);
        }
    } else if (cmd_name[0] == 'touch') {
        // Create a new empty file
        pid = fork();
        if (pid == 0) {
            // Child process
            exec("touch", cmd_args);
        } else {
            // Parent process
            wait(&status);
        }
    } else if (cmd_name[0] == 'echo') {
        // Print a message to the console
        pid = fork();
        if (pid == 0) {
            // Child process
            exec("echo", cmd_args);
        } else {
            // Parent process
            wait(&status);
        }
    } else {
        // Unknown command
        printf("Invalid command. Try again.\n");
    }
}