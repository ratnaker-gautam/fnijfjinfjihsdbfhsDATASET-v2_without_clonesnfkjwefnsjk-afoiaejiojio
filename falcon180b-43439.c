//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"
#define MAX_ARGUMENTS 10

// Function to split a string into an array of strings
char **split(char *string, char delimiter) {
    int count = 0;
    char **result = NULL;
    char *token = strtok(string, delimiter);

    while (token!= NULL) {
        count++;
        result = realloc(result, sizeof(char *) * count);
        result[count - 1] = strdup(token);
        token = strtok(NULL, delimiter);
    }

    return result;
}

// Function to execute a command
void execute_command(char **arguments) {
    if (arguments[0] == NULL) {
        return;
    }

    pid_t pid;
    int status;

    switch (fork()) {
        case -1: // Error forking
            fprintf(stderr, "Error forking\n");
            exit(1);
        case 0: // Child process
            if (execvp(arguments[0], arguments) == -1) {
                fprintf(stderr, "Error executing command\n");
                exit(1);
            }
            break;
        default: // Parent process
            do {
                waitpid(pid, &status, WUNTRACED);
            } while (!WIFEXITED(status) &&!WIFSIGNALED(status));

            if (WIFEXITED(status)) {
                exit(WEXITSTATUS(status));
            } else if (WIFSIGNALED(status)) {
                fprintf(stderr, "Command terminated by signal %d\n", WTERMSIG(status));
                exit(1);
            } else {
                fprintf(stderr, "Error waiting for command\n");
                exit(1);
            }
            break;
    }
}

// Function to print the prompt and read a command from the user
void read_command(char *prompt) {
    printf("%s", prompt);
    fflush(stdout);

    char input[MAX_COMMAND_LENGTH];
    fgets(input, MAX_COMMAND_LENGTH, stdin);

    char *command = strtok(input, "\n");
    char **arguments = split(command, " ");

    execute_command(arguments);
}

// Main function
int main() {
    char *username = getlogin();
    char *home_directory = getenv("HOME");
    char *prompt = malloc(sizeof(char) * (strlen(username) + strlen(home_directory) + 4));
    sprintf(prompt, "%s@%s:%s>", username, basename(home_directory), getcwd(NULL, 0));

    while (1) {
        read_command(prompt);
    }

    return 0;
}