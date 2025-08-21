//MISTRAL-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_TOKENS 64
#define MAX_CMD_LENGTH 256

char *tokens[MAX_TOKENS];
int num_tokens;

void parse_command(char *line) {
    char *token = strtok(line, " ");
    num_tokens = 0;

    while (token != NULL) {
        tokens[num_tokens++] = token;
        token = strtok(NULL, " ");
    }
}

void execute_command() {
    pid_t pid;
    int status;
    int i;

    if (num_tokens < 1) {
        printf("Shell: command not found\n");
        return;
    }

    pid = fork();

    if (pid == 0) {
        // Child process

        if (num_tokens > 1) {
            for (i = 0; i < num_tokens - 1; i++) {
                if (i == 0 && strcmp(tokens[i], ">") == 0) {
                    int output_fd = open(tokens[i + 1], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
                    dup2(output_fd, STDOUT_FILENO);
                    close(output_fd);
                    i++;
                } else if (i == 0 && strcmp(tokens[i], "<") == 0) {
                    int input_fd = open(tokens[i + 1], O_RDONLY, S_IRUSR | S_IRGRP | S_IROTH);
                    dup2(input_fd, STDIN_FILENO);
                    close(input_fd);
                    i++;
                }
            }

            if (num_tokens > 1 && strcmp(tokens[num_tokens - 1], "&") == 0) {
                tokens[num_tokens - 1][strlen(tokens[num_tokens - 1]) - 1] = '\0';
                num_tokens--;
            }

            execvp(tokens[0], tokens);
            perror("Shell: command not found");
            exit(1);
        } else {
            execvp(tokens[0], tokens);
            perror("Shell: command not found");
            exit(1);
        }
    } else if (pid > 0) {
        // Parent process
        wait(&status);
    } else {
        perror("Shell: fork failed");
        exit(1);
    }
}

int main() {
    char line[MAX_INPUT_SIZE];

    while (1) {
        printf("%s> ", "MyShell");
        fgets(line, MAX_INPUT_SIZE, stdin);
        line[strlen(line)] = '\0';

        if (strcmp(line, "exit\n") == 0) {
            break;
        }

        parse_command(line);
        execute_command();
    }

    return 0;
}