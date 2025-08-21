//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARG_SIZE 100

void prompt() {
    printf("✨ MyShell > ");
}

void parse_input(char *input, char **args) {
    int position = 0;
    char *token = strtok(input, " \n");
    while (token != NULL) {
        args[position++] = token;
        token = strtok(NULL, " \n");
    }
    args[position] = NULL; // Null-terminate the arguments
}

void execute_command(char **args) {
    if (strcmp(args[0], "exit") == 0) {
        printf("🚀 Exiting MyShell. Have a great day!\n");
        exit(0);
    } else if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            fprintf(stderr, "📁 cd: missing argument\n");
        } else if (chdir(args[1]) != 0) {
            perror("📁 cd");
        }
    } else if (strcmp(args[0], "help") == 0) {
        printf("🛠️  Welcome to MyShell!\n");
        printf("Available commands:\n");
        printf(" - cd [directory]: Change the current directory.\n");
        printf(" - help: Display this help information.\n");
        printf(" - exit: Exit MyShell.\n");
    } else {
        pid_t pid, wpid;
        int status;

        if ((pid = fork()) == 0) {
            // Child process
            if (execvp(args[0], args) == -1) {
                perror("❌ Error executing command");
            }
            exit(EXIT_FAILURE);
        } else if (pid < 0) {
            perror("❌ Fork error");
        } else {
            // Parent process
            do {
                wpid = waitpid(pid, &status, WUNTRACED);
            } while (!WIFEXITED(status) && !WIFSIGNALED(status));
        }
    }
}

void signal_handler(int signal) {
    printf("\n💬 Signal %d caught. You can use 'exit' to quit!\n", signal);
}

int main() {
    char input[MAX_INPUT_SIZE];
    char *args[MAX_ARG_SIZE];

    signal(SIGINT, signal_handler); // Handle Ctrl+C

    while (1) {
        prompt(); // Show the prompt
        if (fgets(input, MAX_INPUT_SIZE, stdin) == NULL) {
            printf("\n❌ An error occurred while reading input. Exiting.\n");
            exit(EXIT_FAILURE);
        }
        parse_input(input, args); // Parse the input
        execute_command(args); // Execute the command
    }
    
    return 0;
}