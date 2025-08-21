//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <pthread.h>

#define MAX_COMMANDS 100
#define MAX_ARGUMENTS 100
#define MAX_PIPE_SIZE 100

char *command_table[MAX_COMMANDS];
int num_commands;

void execute_command(char **arguments) {
    pid_t pid;
    int status;

    if (arguments[0] == NULL) {
        fprintf(stderr, "No command specified.\n");
        exit(1);
    }

    pid = fork();

    if (pid == -1) {
        fprintf(stderr, "Fork failed.\n");
        exit(1);
    } else if (pid == 0) {
        if (execvp(arguments[0], arguments) == -1) {
            fprintf(stderr, "Command not found.\n");
            exit(1);
        }
    } else {
        waitpid(pid, &status, 0);
    }
}

void handle_input(char *input) {
    char *token;
    char **arguments;
    int num_arguments;
    int background;

    num_arguments = 0;
    arguments = malloc(MAX_ARGUMENTS * sizeof(char *));

    token = strtok(input, " ");
    while (token!= NULL) {
        arguments[num_arguments++] = token;
        token = strtok(NULL, " ");
    }

    background = 0;
    if (input[strlen(input) - 1] == '&') {
        background = 1;
        input[strlen(input) - 1] = '\0';
    }

    execute_command(arguments);

    if (!background) {
        free(arguments);
    }
}

void *shell_loop(void *arg) {
    char input[MAX_ARGUMENTS];

    while (1) {
        printf("> ");
        fgets(input, MAX_ARGUMENTS, stdin);

        handle_input(input);
    }

    return NULL;
}

int main() {
    pthread_t thread_id;
    int i;

    for (i = 0; i < MAX_COMMANDS; i++) {
        command_table[i] = NULL;
    }

    num_commands = 0;
    command_table[num_commands++] = strdup("ls");
    command_table[num_commands++] = strdup("cd");
    command_table[num_commands++] = strdup("pwd");
    command_table[num_commands++] = strdup("exit");

    pthread_create(&thread_id, NULL, shell_loop, NULL);

    pthread_join(thread_id, NULL);

    return 0;
}