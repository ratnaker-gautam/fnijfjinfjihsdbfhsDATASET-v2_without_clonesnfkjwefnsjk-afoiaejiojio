//Falcon-180B DATASET v1.0 Category: System administration ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

void execute_command(char *command) {
    pid_t pid;
    int status;

    pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(1);
    } else if (pid == 0) {
        char *args[MAX_ARGUMENTS];
        int argc = 0;

        args[argc++] = strtok(command, DELIM);

        while ((args[argc] = strtok(NULL, DELIM))!= NULL) {
            argc++;
        }

        execvp(args[0], args);
        perror("execvp");
        exit(1);
    } else {
        waitpid(pid, &status, 0);
    }
}

void loop(char *prompt) {
    char input[MAX_COMMAND_LENGTH];

    printf("%s", prompt);
    fgets(input, MAX_COMMAND_LENGTH, stdin);

    input[strcspn(input, "\n")] = '\0';

    execute_command(input);
}

int main() {
    char *username = getlogin();

    if (username == NULL) {
        fprintf(stderr, "Error: Unable to get username\n");
        exit(1);
    }

    printf("Welcome, %s! Type 'help' for a list of available commands.\n", username);

    loop("> ");

    return 0;
}