//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

// Function to split a string into tokens
int split_string(char* str, char** tokens) {
    int num_tokens = 0;
    char* token = strtok(str, " ");
    while (token!= NULL) {
        tokens[num_tokens++] = token;
        token = strtok(NULL, " ");
    }
    return num_tokens;
}

// Function to execute a command
void execute_command(char** tokens) {
    if (tokens[0] == NULL || strlen(tokens[0]) == 0) {
        return;
    }

    pid_t pid = fork();
    if (pid == 0) {
        execvp(tokens[0], tokens);
        perror("Error executing command");
        exit(1);
    } else if (pid < 0) {
        perror("Error forking");
        exit(1);
    } else {
        waitpid(pid, NULL, 0);
    }
}

// Function to handle user input
void handle_input(char* input) {
    char* tokens[MAX_LINE_LENGTH];
    int num_tokens = split_string(input, tokens);

    if (num_tokens == 0) {
        return;
    }

    execute_command(tokens);
}

// Main function
int main() {
    while (1) {
        printf("> ");
        char input[MAX_LINE_LENGTH];
        fgets(input, MAX_LINE_LENGTH, stdin);
        handle_input(input);
    }

    return 0;
}