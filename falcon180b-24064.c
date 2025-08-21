//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"

char **split_command(char *command) {
    int buf_size = MAX_COMMAND_LENGTH;
    int argc = 0;
    char **argv = malloc(buf_size * sizeof(char*));
    char *token = strtok(command, DELIM);

    while (token!= NULL) {
        argv[argc] = strdup(token);
        argc++;
        if (argc >= buf_size) {
            buf_size += MAX_COMMAND_LENGTH;
            argv = realloc(argv, buf_size * sizeof(char*));
        }
        token = strtok(NULL, DELIM);
    }
    argv[argc] = NULL;
    return argv;
}

pid_t fork() {
    pid_t pid;
    if ((pid = fork()) == 0) {
        return pid;
    } else if (pid < 0) {
        fprintf(stderr, "Error forking process: %s\n", strerror(errno));
        exit(1);
    } else {
        return pid;
    }
}

int execute_command(char **argv) {
    pid_t pid;
    int status;

    if (argv[0] == NULL) {
        fprintf(stderr, "Invalid command\n");
        return 1;
    }

    pid = fork();

    if (pid == 0) {
        if (execvp(argv[0], argv) == -1) {
            fprintf(stderr, "Error executing command: %s\n", strerror(errno));
            exit(1);
        }
    } else {
        waitpid(pid, &status, 0);
    }

    return 0;
}

void loop(char *prompt) {
    char input[MAX_COMMAND_LENGTH];
    char **argv;

    printf("%s", prompt);
    fgets(input, MAX_COMMAND_LENGTH, stdin);
    argv = split_command(input);
    execute_command(argv);
    free(argv);
}

int main() {
    char *username = getlogin();
    char prompt[strlen(username) + 4];

    snprintf(prompt, sizeof(prompt), "%s@localhost:~$ ", username);

    loop(prompt);

    return 0;
}