//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <errno.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 256
#define DELIM " \t\r\n\a"

void execute_command(char *command) {
    pid_t pid;
    int status;

    if (command == NULL) {
        fprintf(stderr, "Error: NULL command.\n");
        return;
    }

    pid = fork();

    if (pid == -1) {
        fprintf(stderr, "Error: Failed to fork.\n");
        return;
    } else if (pid == 0) {
        char *args[MAX_ARGUMENTS];
        int argc = 0;

        args[argc++] = strtok(command, DELIM);

        while ((args[argc] = strtok(NULL, DELIM))!= NULL) {
            argc++;
        }

        execvp(args[0], args);

        fprintf(stderr, "Error: Failed to execute command '%s'.\n", command);
        exit(EXIT_FAILURE);
    } else {
        waitpid(pid, &status, 0);
    }
}

void process_input(char *input) {
    char *command;

    command = strtok(input, DELIM);

    while (command!= NULL) {
        execute_command(command);
        command = strtok(NULL, DELIM);
    }
}

int main(int argc, char **argv) {
    char input[MAX_COMMAND_LENGTH];

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        fprintf(stderr, "Error: Failed to open file '%s'.\n", argv[1]);
        return EXIT_FAILURE;
    }

    while (fgets(input, MAX_COMMAND_LENGTH, file)!= NULL) {
        process_input(input);
    }

    fclose(file);

    return EXIT_SUCCESS;
}