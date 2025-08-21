//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 100

void execute_command(char *cmd) {
    char *args[MAX_ARGS];
    char *token = strtok(cmd, " \n");
    int i = 0;

    while (token != NULL) {
        args[i++] = token;
        token = strtok(NULL, " \n");
    }
    args[i] = NULL;

    if (i == 0) return; // No command entered

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        return;
    } else if (pid == 0) { // Child process
        if (execvp(args[0], args) < 0) {
            perror("exec failed");
            exit(1);
        }
    } else { // Parent process
        wait(NULL); // Wait for the child to finish
    }
}

void display_prompt() {
    char cwd[1024];
    getcwd(cwd, sizeof(cwd));
    printf("shell:%s$ ", cwd);
}

int main() {
    char cmd[MAX_CMD_LEN];

    while (1) {
        display_prompt();
        if (!fgets(cmd, sizeof(cmd), stdin)) {
            break;
        }

        // Shape-shifting functionality: handle exit command
        if (strcmp(cmd, "exit\n") == 0) {
            printf("Exiting the shell. Goodbye!\n");
            break;
        }

        // Execute the command
        execute_command(cmd);
    }

    return 0;
}