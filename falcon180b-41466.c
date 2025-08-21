//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"

// Function prototypes
char **split_command(char *command);
pid_t launch_shell(char **args);
void execute_command(char **args);
char *read_line(FILE *stream);

int main() {
    char input_buffer[MAX_COMMAND_LENGTH];
    char *command;
    char **args;

    printf("Sherlock Shell > ");
    fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);
    command = strtok(input_buffer, DELIM);

    while (command!= NULL) {
        args = split_command(command);
        launch_shell(args);
        command = strtok(NULL, DELIM);
    }

    return 0;
}

// Splits a command string into an array of arguments
char **split_command(char *command) {
    int argc = 0;
    char **args = NULL;
    char *token;

    token = strtok(command, DELIM);
    while (token!= NULL) {
        argc++;
        args = realloc(args, sizeof(char *) * argc);
        args[argc - 1] = token;
        token = strtok(NULL, DELIM);
    }
    args[argc] = NULL;

    return args;
}

// Launches a shell to execute the given command
pid_t launch_shell(char **args) {
    pid_t pid;
    int status;

    pid = fork();
    if (pid == 0) {
        execute_command(args);
        exit(EXIT_SUCCESS);
    } else if (pid < 0) {
        perror("Fork Failed");
        exit(EXIT_FAILURE);
    } else {
        waitpid(pid, &status, 0);
    }

    return pid;
}

// Executes the given command using system() function
void execute_command(char **args) {
    system(args[0]);
}

// Reads a line from the given stream
char *read_line(FILE *stream) {
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    getline(&line, &len, stream);

    return line;
}