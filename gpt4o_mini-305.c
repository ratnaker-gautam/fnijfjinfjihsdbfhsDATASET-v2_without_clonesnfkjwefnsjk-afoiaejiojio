//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_NUM_ARGUMENTS 100

void handle_signal(int signal) {
    if (signal == SIGINT) {
        printf("\nCaught SIGINT, use 'exit' to leave the shell.\n");
    }
}

void parse_command(char *command, char **args) {
    char *token;
    int i = 0;

    token = strtok(command, " \n\t");
    while (token != NULL && i < MAX_NUM_ARGUMENTS) {
        args[i++] = token;
        token = strtok(NULL, " \n\t");
    }
    args[i] = NULL; // Last argument should be NULL for execvp
}

int execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    pid = fork();
    if (pid == 0) {
        // In child process
        if (execvp(args[0], args) == -1) {
            perror("shell");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("shell");
    } else {
        // In parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
    return 1; // Assume success
}

void shell_loop() {
    char command[MAX_COMMAND_LENGTH];
    char *args[MAX_NUM_ARGUMENTS];

    while (1) {
        printf("my_shell> ");
        if (!fgets(command, sizeof(command), stdin)) {
            break; // Exit if error or EOF
        }

        // Handle exit command
        if (strncmp(command, "exit", 4) == 0) {
            printf("Exiting the shell...\n");
            break;
        }

        parse_command(command, args);
        if (args[0] != NULL) {
            execute_command(args);
        }
    }
}

int main() {
    struct sigaction sa;
    sa.sa_handler = handle_signal;
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);

    printf("Welcome to My Shell! Type 'exit' to quit.\n");
    shell_loop();

    return 0;
}