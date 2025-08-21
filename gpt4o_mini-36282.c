//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_COMMANDS 10
#define MAX_BUFFER 1024
#define PROMPT "NeonShell> "

void sigchld_handler(int signo) {
    while(waitpid(-1, NULL, WNOHANG) > 0);
}

void parse_command(char* input, char** commands) {
    char* token;
    int idx = 0;

    token = strtok(input, "|");
    while (token != NULL && idx < MAX_COMMANDS) {
        commands[idx] = token;
        idx++;
        token = strtok(NULL, "|");
    }
    commands[idx] = NULL; // NULL terminate the commands array
}

void execute_command(char* command) {
    char* args[MAX_COMMANDS];
    char* token;
    int idx = 0;

    token = strtok(command, " \n");
    while (token != NULL && idx < MAX_COMMANDS - 1) {
        args[idx] = token;
        idx++;
        token = strtok(NULL, " \n");
    }
    args[idx] = NULL; // NULL terminate args array

    if (execvp(args[0], args) == -1) {
        fprintf(stderr, "NeonShell Error: Command not found: %s\n", args[0]);
        exit(EXIT_FAILURE);
    }
}

void run_pipeline(char* commands[]) {
    int num_cmds = 0, pipes[2 * MAX_COMMANDS];
    pid_t pid;

    while (commands[num_cmds] != NULL) {
        if (num_cmds < MAX_COMMANDS) {
            if (pipe(pipes + num_cmds * 2) == -1) {
                fprintf(stderr, "NeonShell Error: Pipe error.\n");
                exit(EXIT_FAILURE);
            }
        }

        if ((pid = fork()) == 0) {
            // Child process
            if (num_cmds != 0) { // Not the first command
                dup2(pipes[(num_cmds - 1) * 2], 0); // Read from previous pipe
            }
            if (commands[num_cmds + 1] != NULL) { // Not the last command
                dup2(pipes[num_cmds * 2 + 1], 1); // Write to next pipe
            }
            for (int i = 0; i < 2 * num_cmds; i++) {
                close(pipes[i]); // Close all pipe fds
            }
            execute_command(commands[num_cmds]);
            exit(EXIT_SUCCESS);
        } else if (pid < 0) {
            fprintf(stderr, "NeonShell Error: Fork error.\n");
            exit(EXIT_FAILURE);
        }
        num_cmds++;
    }

    for (int i = 0; i < 2 * (num_cmds - 1); i++) {
        close(pipes[i]); // Close all pipes
    }

    for (int i = 0; i < num_cmds; i++) {
        wait(NULL); // Wait for all child processes
    }
}

int main() {
    char input[MAX_BUFFER];
    char* commands[MAX_COMMANDS];

    struct sigaction sa;
    sa.sa_handler = sigchld_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    sigaction(SIGCHLD, &sa, NULL);

    while (1) {
        printf(PROMPT);
        if (!fgets(input, sizeof(input), stdin)) {
            break; // Exit on EOF
        }

        // Remove trailing newline if exists
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("NeonShell shutting down...\n");
            break;
        }

        if (strlen(input) == 0) {
            continue; // Ignore empty line
        }

        parse_command(input, commands);
        run_pipeline(commands);
    }

    return 0;
}