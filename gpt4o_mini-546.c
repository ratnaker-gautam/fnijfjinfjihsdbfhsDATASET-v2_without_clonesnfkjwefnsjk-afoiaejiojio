//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARG_SIZE 100

void print_prompt() {
    printf("mysh> ");
    fflush(stdout);
}

void parse_input(char *input, char **args) {
    char *token = strtok(input, " \n");
    int position = 0;

    while (token != NULL) {
        args[position++] = token;
        token = strtok(NULL, " \n");
    }
    args[position] = NULL;
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    if ((pid = fork()) == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("mysh");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("mysh");
    } else {
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void change_directory(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "mysh: cd: missing argument\n");
    } else {
        if (chdir(args[1]) != 0) {
            perror("mysh");
        }
    }
}

int main() {
    char input[MAX_INPUT_SIZE];
    char *args[MAX_ARG_SIZE];
    int running = 1;

    while (running) {
        print_prompt();

        if (fgets(input, sizeof(input), stdin) == NULL) {
            // Handle end of input (Ctrl+D)
            printf("\n");
            break;
        }

        // Check for exit command
        if (strcmp(input, "exit\n") == 0) {
            running = 0;
            continue;
        }

        // Change directory command
        if (strncmp(input, "cd ", 3) == 0) {
            char *cmd = input + 3;
            parse_input(cmd, args);
            change_directory(args);
            continue;
        }

        // Parse user input for commands
        parse_input(input, args);
        if (args[0] != NULL) {
            execute_command(args);
        }
    }

    return 0;
}