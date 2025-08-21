//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARG_SIZE 100
#define DELIMITER " \t\n"

void execute_command(char **args);
void parse_input(char *input, char **args);
void shell_loop();
void print_prompt();

int main() {
    shell_loop();
    return 0;
}

void shell_loop() {
    char input[MAX_INPUT_SIZE];
    char *args[MAX_ARG_SIZE];

    while (1) {
        print_prompt(); // Print the shell prompt
        if (!fgets(input, MAX_INPUT_SIZE, stdin)) {
            perror("fgets failed");
            continue;
        }
        parse_input(input, args); // Parse input into arguments
        if (args[0] != NULL) // There is some command to execute
            execute_command(args);
    }
}

void print_prompt() {
    printf("mathshell> ");
}

void parse_input(char *input, char **args) {
    int i = 0;
    char *token = strtok(input, DELIMITER);
    while (token != NULL && i < MAX_ARG_SIZE - 1) {
        args[i++] = token; // Assign each token to the args array
        token = strtok(NULL, DELIMITER);
    }
    args[i] = NULL; // Last element of args should be NULL
}

void execute_command(char **args) {
    if (strcmp(args[0], "exit") == 0) { // Check for exit command
        exit(0);
    } else if (strcmp(args[0], "help") == 0) { // Check for help command
        printf("Simple Unix-like Shell - Math Operations\n");
        printf("Available commands:\n");
        printf("1. help - Show this help menu\n");
        printf("2. exit - Exit the shell\n");
        printf("3. add <num1> <num2> - Add two numbers\n");
        printf("4. sub <num1> <num2> - Subtract two numbers\n");
        printf("5. mul <num1> <num2> - Multiply two numbers\n");
        printf("6. div <num1> <num2> - Divide two numbers\n");
        return;
    } else if (strcmp(args[0], "add") == 0) {
        if (args[1] && args[2]) {
            double num1 = atof(args[1]);
            double num2 = atof(args[2]);
            printf("Result: %.2f\n", num1 + num2);
        } else {
            printf("Usage: add <num1> <num2>\n");
        }
        return;
    } else if (strcmp(args[0], "sub") == 0) {
        if (args[1] && args[2]) {
            double num1 = atof(args[1]);
            double num2 = atof(args[2]);
            printf("Result: %.2f\n", num1 - num2);
        } else {
            printf("Usage: sub <num1> <num2>\n");
        }
        return;
    } else if (strcmp(args[0], "mul") == 0) {
        if (args[1] && args[2]) {
            double num1 = atof(args[1]);
            double num2 = atof(args[2]);
            printf("Result: %.2f\n", num1 * num2);
        } else {
            printf("Usage: mul <num1> <num2>\n");
        }
        return;
    } else if (strcmp(args[0], "div") == 0) {
        if (args[1] && args[2]) {
            double num1 = atof(args[1]);
            double num2 = atof(args[2]);
            if (num2 != 0) {
                printf("Result: %.2f\n", num1 / num2);
            } else {
                printf("Error: Division by zero!\n");
            }
        } else {
            printf("Usage: div <num1> <num2>\n");
        }
        return;
    } else {
        printf("Unknown command: %s\n", args[0]);
    }
}