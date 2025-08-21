//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD 1024
#define MAX_ARGS 100

void parseInput(char *input, char **args) {
    while (*input != '\0') {
        while (*input == ' ') input++; // Skip spaces
        if (*input == '\0') break;
        *args++ = input;
        while (*input != ' ' && *input != '\0') input++;
        if (*input != '\0') {
            *input++ = '\0'; // Null-terminate the current argument
        }
    }
    *args = NULL; // End of args
}

void executeCommand(char **args) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
    } else if (pid == 0) {
        // In child process
        if (execvp(args[0], args) == -1) {
            perror("Execution failed");
        }
        exit(EXIT_FAILURE); // Exit if exec fails
    } else {
        // In parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

void shellLoop() {
    char input[MAX_CMD];
    char *args[MAX_ARGS];

    while (1) {
        printf("cryptic_shell> "); // Prompt
        if (fgets(input, sizeof(input), stdin) == NULL) {
            if (feof(stdin)) {
                break; // EOF received
            }
            perror("Read failed");
            continue;
        }
        
        input[strcspn(input, "\n")] = 0; // Remove newline

        if (strcmp(input, "exit") == 0) {
            break; // Exit on "exit"
        }

        parseInput(input, args);
        if (args[0] != NULL) {
            executeCommand(args);
        }
    }
}

int main() {
    printf("Welcome to Cryptic Shell!\n");
    printf("Type 'exit' to leave the shell.\n");
    shellLoop();
    printf("Goodbye!\n");
    return 0;
}