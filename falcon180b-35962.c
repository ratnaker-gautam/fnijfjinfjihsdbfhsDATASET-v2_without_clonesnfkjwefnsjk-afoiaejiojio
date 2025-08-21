//Falcon-180B DATASET v1.0 Category: System administration ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

typedef struct {
    char **arguments;
    int num_arguments;
} Command;

int execute_command(Command *command) {
    pid_t pid;
    int status;

    if (command->num_arguments == 0) {
        fprintf(stderr, "Error: No command specified.\n");
        return 1;
    }

    pid = fork();

    if (pid == -1) {
        perror("fork");
        return 1;
    } else if (pid == 0) {
        execvp(command->arguments[0], command->arguments);
        perror("execvp");
        exit(1);
    } else {
        waitpid(pid, &status, 0);
        if (WIFEXITED(status)) {
            return WEXITSTATUS(status);
        } else if (WIFSIGNALED(status)) {
            fprintf(stderr, "Command terminated by signal %d.\n", WTERMSIG(status));
            return 1;
        } else {
            fprintf(stderr, "Unknown error occurred.\n");
            return 1;
        }
    }
}

int launch_shell(void) {
    char input[MAX_COMMAND_LENGTH];
    Command command;

    printf("Entering shell...\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        command.arguments = NULL;
        command.num_arguments = 0;

        if (input[0] == '\n') {
            continue;
        }

        char *token = strtok(input, DELIM);
        while (token!= NULL) {
            command.arguments = realloc(command.arguments, sizeof(char *) * ++command.num_arguments);
            command.arguments[command.num_arguments - 1] = strdup(token);
            token = strtok(NULL, DELIM);
        }

        execute_command(&command);
    }

    return 0;
}

int main(int argc, char **argv) {
    launch_shell();

    return 0;
}