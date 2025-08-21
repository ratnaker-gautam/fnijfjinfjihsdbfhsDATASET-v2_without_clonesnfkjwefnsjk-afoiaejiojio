//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARG_SIZE 100

void print_welcome_message() {
    printf("Welcome to the Peaceful Shell 🌼\n");
    printf("Type 'exit' to leave. Enjoy a calming experience!\n\n");
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    if ((pid = fork()) == -1) {
        perror("fork");
        return;
    }

    if (pid == 0) {
        // In child process
        if (execvp(args[0], args) == -1) {
            perror("exec");
            exit(EXIT_FAILURE);
        }
    } else {
        // In parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void parse_input(char *input, char **args) {
    int position = 0;
    char *token = strtok(input, " \n");

    while (token != NULL) {
        args[position++] = token;
        token = strtok(NULL, " \n");
    }
    args[position] = NULL; // Null-terminate the list
}

void start_shell() {
    char input[MAX_INPUT_SIZE];
    char *args[MAX_ARG_SIZE];

    while (1) {
        printf("🌼 Peaceful Shell> ");
        if (!fgets(input, sizeof(input), stdin)) {
            break; // End of input
        }

        if (strcmp(input, "exit\n") == 0) {
            printf("Thank you for using Peaceful Shell! 🌼\n");
            break;
        }

        // Parse the input into arguments
        parse_input(input, args);

        // Execute the command
        execute_command(args);
    }
}

int main() {
    print_welcome_message();
    start_shell();
    return 0;
}