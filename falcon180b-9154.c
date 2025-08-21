//Falcon-180B DATASET v1.0 Category: System administration ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS_LENGTH 256
#define MAX_ENV_LENGTH 1024

char **environ;

int execute_command(char *command) {
    pid_t pid;
    int status;

    if ((pid = fork()) == -1) {
        fprintf(stderr, "Error forking process.\n");
        return 1;
    }

    if (pid == 0) {
        char *args[MAX_ARGS_LENGTH];
        char *envp[MAX_ENV_LENGTH];
        int i, j;

        // Copy environment variables
        for (i = 0; environ[i]!= NULL; i++) {
            envp[i] = strdup(environ[i]);
        }
        envp[i] = NULL;

        // Parse command line arguments
        args[0] = strtok(command, " ");
        for (i = 1; i < MAX_ARGS_LENGTH && args[i - 1]!= NULL; i++) {
            args[i] = strtok(NULL, " ");
        }
        args[i] = NULL;

        // Replace current process with new command
        execve(args[0], args, envp);
        fprintf(stderr, "Error executing command: %s\n", args[0]);
        return 1;
    } else {
        waitpid(pid, &status, 0);
        return WEXITSTATUS(status);
    }
}

int main(int argc, char **argv) {
    char input[MAX_COMMAND_LENGTH];
    char *command;
    int status;

    environ = argv + argc;

    // Set up signal handlers
    signal(SIGINT, SIG_IGN);
    signal(SIGQUIT, SIG_IGN);
    signal(SIGTSTP, SIG_IGN);
    signal(SIGTTOU, SIG_IGN);
    signal(SIGTTIN, SIG_IGN);

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        command = strtok(input, "\n");
        status = execute_command(command);

        if (status == 1) {
            fprintf(stderr, "Command failed.\n");
        }
    }

    return 0;
}