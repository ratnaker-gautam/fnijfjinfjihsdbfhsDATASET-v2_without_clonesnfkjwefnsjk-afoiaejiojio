//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_CMD_LENGTH 1024
#define MAX_NUM_ARGS 100
#define MAX_NUM_PIPES 10

void parse_command(char* command, char** args) {
    char* token = strtok(command, " \n");
    int idx = 0;
    while (token != NULL) {
        args[idx++] = token;
        token = strtok(NULL, " \n");
    }
    args[idx] = NULL;
}

void execute_command(char** args) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) { // Child process
        if (execvp(args[0], args) < 0) {
            perror("Execution failed");
            exit(1);
        }
    } else { // Parent process
        wait(NULL);
    }
}

void change_directory(char* path) {
    if (chdir(path) != 0) {
        perror("chdir failed");
    }
}

void handle_pipes(char* command) {
    int pipe_fds[2 * MAX_NUM_PIPES];
    char* commands[MAX_NUM_PIPES + 1];
    
    int num_cmds = 0;
    commands[num_cmds] = strtok(command, "|");
    while (commands[num_cmds] != NULL) {
        num_cmds++;
        commands[num_cmds] = strtok(NULL, "|");
    }

    for (int i = 0; i < num_cmds; i++) {
        if (i < num_cmds - 1) {
            pipe(pipe_fds + i * 2);
        }

        pid_t pid = fork();
        if (pid < 0) {
            perror("Fork failed");
            exit(1);
        } else if (pid == 0) { // Child process
            if (i > 0) {
                dup2(pipe_fds[(i - 1) * 2], 0); // Read from previous pipe
            }
            if (i < num_cmds - 1) {
                dup2(pipe_fds[i * 2 + 1], 1); // Write to current pipe
            }
            close(pipe_fds[(i - 1) * 2]);
            close(pipe_fds[i * 2 + 1]);
            char* args[MAX_NUM_ARGS];
            parse_command(commands[i], args);
            execvp(args[0], args);
            perror("Exec failed");
            exit(1);
        }
    }

    for (int i = 0; i < num_cmds - 1; i++) {
        close(pipe_fds[i * 2]);
        close(pipe_fds[i * 2 + 1]);
    }
    
    for (int i = 0; i < num_cmds; i++) {
        wait(NULL);
    }
}

int main() {
    char command[MAX_CMD_LENGTH];
    char* args[MAX_NUM_ARGS];

    while (1) {
        printf("shell> ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            break;
        }

        // Check for built-in commands
        if (strstr(command, "exit") != NULL) {
            printf("Exiting shell.\n");
            break;
        } else if (strstr(command, "cd") != NULL) {
            char* path = strtok(command + 3, " \n");
            change_directory(path ? path : getenv("HOME"));
            continue;
        }

        // Handle pipes
        if (strchr(command, '|')) {
            handle_pipes(command);
        } else {
            parse_command(command, args);
            if (args[0] != NULL) {
                execute_command(args);
            }
        }
    }
    return 0;
}