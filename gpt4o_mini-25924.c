//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_NUM_ARGS 100

void execute_command(char **args) {
    pid_t pid = fork();
    if (pid == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("Error executing command");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("Fork failed");
    } else { // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

void parse_input(char *input, char **args) {
    int i = 0;
    args[i] = strtok(input, " \n");
    while (args[i] != NULL) {
        i++;
        args[i] = strtok(NULL, " \n");
    }
}

void print_prompt() {
    char cwd[MAX_INPUT_SIZE];
    getcwd(cwd, sizeof(cwd));
    printf("\n%s$ ", cwd); // Display the current working directory
}

int main() {
    char input[MAX_INPUT_SIZE];
    char *args[MAX_NUM_ARGS];

    printf("Welcome to MyShell! Type 'exit' to quit.\n");

    while (1) {
        print_prompt();

        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("Error reading input");
            continue;
        }

        if (strcmp(input, "exit\n") == 0) {
            break;
        }

        parse_input(input, args);

        if (args[0] != NULL) {
            execute_command(args);
        }
    }

    printf("Exiting MyShell. Goodbye!\n");
    return 0;
}