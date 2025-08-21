//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <dirent.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 100

void execute_command(char **args) {
    pid_t pid = fork();
    
    if (pid == 0) {
        // In child process
        if (execvp(args[0], args) == -1) {
            perror("Shell Error");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("Shell Error");
    } else {
        // In parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

void cd(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "Shell Error: cd command needs a path\n");
    } else {
        if (chdir(args[1]) != 0) {
            perror("Shell Error");
        }
    }
}

void list_directory() {
    struct dirent *entry;
    DIR *dp = opendir(".");

    if (dp == NULL) {
        perror("Shell Error");
        return;
    }

    while ((entry = readdir(dp))) {
        printf("%s\n", entry->d_name);
    }

    closedir(dp);
}

int main() {
    char command[MAX_COMMAND_LENGTH];
    char *args[MAX_ARGUMENTS];
    char *token;
    
    printf("Welcome to My Simple Unix-like Shell!\n");
    printf("Type 'exit' to quit or 'cd <directory>' to change directories\n");

    while (1) {
        printf("> ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            perror("Shell Error");
            break;
        }

        command[strcspn(command, "\n")] = 0; // Remove newline character

        // Tokenize input command
        int idx = 0;
        token = strtok(command, " ");
        while (token != NULL) {
            args[idx++] = token;
            token = strtok(NULL, " ");
        }
        args[idx] = NULL; // NULL-terminate the arguments array

        // Built-in commands
        if (args[0] == NULL) {
            continue; // Empty command
        } else if (strcmp(args[0], "exit") == 0) {
            printf("Exiting the shell. Thank you for using it!\n");
            break;
        } else if (strcmp(args[0], "cd") == 0) {
            cd(args);
            continue;
        } else if (strcmp(args[0], "ls") == 0) {
            list_directory();
            continue;
        }

        // For other commands, execute them normally
        execute_command(args);
    }

    return 0;
}