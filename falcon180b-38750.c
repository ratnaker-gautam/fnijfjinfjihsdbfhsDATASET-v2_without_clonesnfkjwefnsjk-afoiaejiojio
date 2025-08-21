//Falcon-180B DATASET v1.0 Category: System administration ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"

char **split_command(char *command) {
    int buf_size = MAX_COMMAND_LENGTH;
    char **tokens = malloc(sizeof(char *) * buf_size);
    int num_tokens = 0;
    char *token = strtok(command, DELIM);

    while (token!= NULL) {
        if (num_tokens == buf_size) {
            buf_size += MAX_COMMAND_LENGTH;
            tokens = realloc(tokens, sizeof(char *) * buf_size);
        }
        tokens[num_tokens++] = strdup(token);
        token = strtok(NULL, DELIM);
    }
    tokens[num_tokens] = NULL;

    return tokens;
}

void execute_command(char **tokens) {
    pid_t pid;
    int status;

    if (tokens[0] == NULL) {
        return;
    }

    pid = fork();

    if (pid == -1) {
        fprintf(stderr, "Failed to fork\n");
        exit(1);
    } else if (pid > 0) {
        waitpid(pid, &status, 0);
    } else {
        execvp(tokens[0], tokens);
        fprintf(stderr, "Failed to execute command\n");
        exit(1);
    }
}

void loop(int fd) {
    char input_buffer[MAX_COMMAND_LENGTH];
    char **tokens;

    while (1) {
        memset(input_buffer, 0, MAX_COMMAND_LENGTH);
        read(fd, input_buffer, MAX_COMMAND_LENGTH);

        tokens = split_command(input_buffer);
        execute_command(tokens);

        for (int i = 0; tokens[i]!= NULL; i++) {
            free(tokens[i]);
        }
        free(tokens);
    }
}

int main() {
    int master_fd, slave_fd;

    if (pipe(master_fd) == -1) {
        fprintf(stderr, "Failed to create pipe\n");
        exit(1);
    }

    if (fork() == 0) {
        close(master_fd);
        loop(slave_fd);
    } else {
        close(slave_fd);

        while (1) {
            char input_buffer[MAX_COMMAND_LENGTH];
            read(master_fd, input_buffer, MAX_COMMAND_LENGTH);

            char **tokens = split_command(input_buffer);
            execute_command(tokens);

            for (int i = 0; tokens[i]!= NULL; i++) {
                free(tokens[i]);
            }
            free(tokens);
        }
    }

    return 0;
}