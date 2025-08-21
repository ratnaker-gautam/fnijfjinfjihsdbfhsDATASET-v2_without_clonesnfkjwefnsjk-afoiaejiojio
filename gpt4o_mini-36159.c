//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LENGTH 1024
#define MAX_ARGS 100

void greet_user() {
    printf("Welcome to the SillyShell 3000! Where every command makes your day a little brighter!\n");
}

void launch_command(char **args) {
    pid_t pid = fork();
    if (pid == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("SillyShell: ");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) { // Error forking
        perror("SillyShell: ");
    } else { // Parent process
        wait(NULL);
    }
}

void tokenize_input(char *input, char **args) {
    char *token = strtok(input, " \n");
    int position = 0;
    while (token != NULL) {
        args[position++] = token;
        token = strtok(NULL, " \n");
    }
    args[position] = NULL; // Last argument should be NULL
}

void funny_response(char *input) {
    if (strcmp(input, "tell me a joke") == 0) {
        printf("Why do programmers prefer dark mode? Because light attracts bugs!\n");
    } 
    else if (strcmp(input, "do a dance") == 0) {
        printf("The SillyShell is doing the cha-cha-chá!\n");
    }
    else if (strcmp(input, "sing a song") == 0) {
        printf("La la la! I'm a little shell, short and stout...\n");
    }
    else {
        printf("SillyShell: I don't know that trick yet!\n");
    }
}

int main() {
    char input[MAX_CMD_LENGTH];
    char *args[MAX_ARGS];

    greet_user();

    while (1) {
        printf("SillyShell3000> ");
        if (fgets(input, MAX_CMD_LENGTH, stdin) == NULL) {
            perror("SillyShell: ");
            continue;
        }

        // Funny interaction
        funny_response(input);

        // Remove the funny command from the input
        // This assumes no funny command begins with the same text.
        if (strncmp(input, "tell me a joke", 15) == 0 || 
            strncmp(input, "do a dance", 10) == 0 || 
            strncmp(input, "sing a song", 11) == 0) {
            continue; // Don't process it as a shell command
        }

        // Tokenize the input to command and arguments
        tokenize_input(input, args);

        // Check if the user wants to exit
        if (args[0] == NULL) {
            continue; // Empty command
        }
        if (strcmp(args[0], "exit") == 0) {
            printf("Exiting SillyShell 3000. Remember, laughter is always the best debugger! Bye!\n");
            break;
        }

        launch_command(args);
    }

    return 0;
}