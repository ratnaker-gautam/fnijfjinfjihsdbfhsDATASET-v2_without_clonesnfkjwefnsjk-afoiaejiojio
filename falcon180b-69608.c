//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define MAX_LINE_SIZE 1024
#define MAX_NUM_ARGS 256

// Function to remove non-alphanumeric characters from a string
void sanitize_input(char* input) {
    int i = 0;
    int j = 0;
    while (input[i]) {
        if (isalnum(input[i])) {
            input[j++] = input[i];
        }
        i++;
    }
    input[j] = '\0';
}

// Function to split a string into an array of arguments
void split_input(char* input, char* args[]) {
    int num_args = 0;
    char* token = strtok(input, " ");
    while (token!= NULL && num_args < MAX_NUM_ARGS) {
        args[num_args++] = token;
        token = strtok(NULL, " ");
    }
    args[num_args] = NULL;
}

// Function to execute a command using the system() function
void execute_command(char* command) {
    system(command);
}

// Function to handle user input and execute commands
void handle_input(char* input) {
    char* args[MAX_NUM_ARGS];
    sanitize_input(input);
    split_input(input, args);
    if (args[0] == NULL) {
        printf("Invalid input.\n");
    } else {
        execute_command(args[0]);
    }
}

// Main function
int main() {
    char input[MAX_LINE_SIZE];
    while (fgets(input, MAX_LINE_SIZE, stdin)!= NULL) {
        handle_input(input);
    }
    return 0;
}