//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"

// Function prototypes
char *get_next_token(char *command);
int execute_command(char *command);
void print_prompt(void);

int main(void) {
    char command[MAX_COMMAND_LENGTH];
    while (1) {
        printf("> ");
        if (fgets(command, MAX_COMMAND_LENGTH, stdin) == NULL) {
            printf("Error: Failed to read command.\n");
            return 1;
        }
        command[strcspn(command, "\n")] = '\0'; // Remove newline character

        int status = execute_command(command);
        if (status == 1) {
            printf("Child process terminated abnormally.\n");
        }
    }

    return 0;
}

char *get_next_token(char *command) {
    char *token = strtok(command, DELIM);
    while (token!= NULL) {
        command = token;
        token = strtok(NULL, DELIM);
    }
    return command;
}

int execute_command(char *command) {
    char *argv[MAX_COMMAND_LENGTH / 2]; // Maximum number of arguments is half the command length
    int argc = 0;
    char *token = get_next_token(command);
    while (token!= NULL) {
        argv[argc++] = token;
        if (argc >= MAX_COMMAND_LENGTH / 2) {
            break;
        }
        token = get_next_token(NULL);
    }
    argv[argc] = NULL;

    pid_t pid = fork();
    if (pid == 0) {
        execvp(argv[0], argv);
        perror("execvp");
        exit(1);
    } else if (pid < 0) {
        printf("Error: Failed to fork.\n");
        return 1;
    } else {
        int status;
        waitpid(pid, &status, 0);
        return status;
    }
}

void print_prompt(void) {
    printf("Unix-like Shell > ");
}