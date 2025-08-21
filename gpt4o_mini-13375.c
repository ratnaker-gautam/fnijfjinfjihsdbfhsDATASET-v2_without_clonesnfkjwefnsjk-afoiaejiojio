//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARG_LENGTH 100
#define MAX_NUM_ARGS 100

void execute_command(char *command);
void parse_command(char *command, char **args);
void redirect_input_output(char **args);
void handle_pipeline(char *command);
void print_shell_prompt();

int main() {
    char command[MAX_COMMAND_LENGTH];

    while (1) {
        print_shell_prompt();
        if (fgets(command, sizeof(command), stdin) == NULL) {
            perror("fgets failed");
            continue;
        }

        // Remove newline character
        command[strcspn(command, "\n")] = 0;

        // Handle piping
        if (strchr(command, '|') != NULL) {
            handle_pipeline(command);
        } else {
            execute_command(command);
        }
    }

    return 0;
}

void print_shell_prompt() {
    printf("myshell> ");
    fflush(stdout);
}

void handle_pipeline(char *command) {
    char *command1 = strtok(command, "|");
    char *command2 = strtok(NULL, "|");

    if (command2 == NULL) {
        fprintf(stderr, "Error: Invalid pipeline.\n");
        return;
    }

    int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe failed");
        return;
    }

    if (fork() == 0) {
        // Child process for command 1
        dup2(fd[1], STDOUT_FILENO); // Redirect STDOUT to pipe write end
        close(fd[0]);
        close(fd[1]);
        execute_command(command1);
        exit(0);
    }

    if (fork() == 0) {
        // Child process for command 2
        dup2(fd[0], STDIN_FILENO); // Redirect STDIN to pipe read end
        close(fd[0]);
        close(fd[1]);
        execute_command(command2);
        exit(0);
    }

    close(fd[0]);
    close(fd[1]);
    wait(NULL);
    wait(NULL);
}

void execute_command(char *command) {
    char *args[MAX_NUM_ARGS];
    parse_command(command, args);
    redirect_input_output(args);
    
    if (args[0] == NULL) {
        return; // No command entered
    }

    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("exec failed");
        }
        exit(1);
    } else if (pid < 0) {
        perror("fork failed");
    } else {
        // Parent process
        wait(NULL);
    }
}

void parse_command(char *command, char **args) {
    char *token = strtok(command, " ");
    int i = 0;
    while (token != NULL) {
        args[i++] = token;   // Save the token
        token = strtok(NULL, " ");
    }
    args[i] = NULL;         // Terminate the args array
}

void redirect_input_output(char **args) {
    for (int i = 0; args[i] != NULL; i++) {
        if (strcmp(args[i], ">") == 0) {
            int fd = open(args[i + 1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd == -1) {
                perror("open failed");
                exit(1);
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);
            args[i] = NULL; // Remove redirect from args
        } else if (strcmp(args[i], "<") == 0) {
            int fd = open(args[i + 1], O_RDONLY);
            if (fd == -1) {
                perror("open failed");
                exit(1);
            }
            dup2(fd, STDIN_FILENO);
            close(fd);
            args[i] = NULL; // Remove redirect from args
        }
    }
}