//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMANDS 100
#define MAX_ARGUMENTS 100
#define MAX_PATH 1000

typedef struct {
    char **arguments;
    int argument_count;
    char *command;
} command_t;

command_t commands[MAX_COMMANDS];
int command_count = 0;

void add_command(char *command) {
    commands[command_count].command = command;
    commands[command_count].argument_count = 0;
    commands[command_count].arguments = NULL;
    command_count++;
}

void add_argument(int command_index, char *argument) {
    commands[command_index].arguments = realloc(commands[command_index].arguments, sizeof(char *) * (commands[command_index].argument_count + 1));
    commands[command_index].arguments[commands[command_index].argument_count] = argument;
    commands[command_index].argument_count++;
}

void execute_command(int command_index) {
    pid_t pid;
    int status;

    pid = fork();

    if (pid == 0) {
        char **arguments = commands[command_index].arguments;
        commands[command_index].arguments = NULL;

        execvp(commands[command_index].command, arguments);

        fprintf(stderr, "Error: %s command not found.\n", commands[command_index].command);
        exit(1);
    } else if (pid < 0) {
        fprintf(stderr, "Error: Failed to fork process.\n");
        exit(1);
    } else {
        waitpid(pid, &status, 0);
    }
}

void *shell_loop(void *arg) {
    char input[MAX_PATH];

    while (1) {
        printf("> ");
        fgets(input, MAX_PATH, stdin);

        add_command(input);

        if (strcmp(input, "exit") == 0) {
            break;
        }
    }

    return NULL;
}

int main() {
    pthread_t thread_id;

    pthread_create(&thread_id, NULL, shell_loop, NULL);

    while (1) {
        sleep(1);
    }

    return 0;
}