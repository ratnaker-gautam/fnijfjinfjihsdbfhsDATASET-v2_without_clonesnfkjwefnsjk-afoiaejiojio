//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#include <float.h>
#include <limits.h>
#include <locale.h>
#include <time.h>
#include <errno.h>

#define PI 3.14159265358979323846

// Function to clear the input buffer
void clear_buffer(char* buffer) {
    strcpy(buffer, "");
}

// Function to push a character onto the input buffer
void push_buffer(char* buffer, char c) {
    int len = strlen(buffer);
    buffer[len] = c;
    buffer[len + 1] = '\0';
}

// Function to pop a character from the input buffer
char pop_buffer(char* buffer) {
    int len = strlen(buffer);
    char c = buffer[len - 1];
    buffer[len - 1] = '\0';
    return c;
}

// Function to evaluate the expression in the input buffer
double evaluate_expression(char* buffer) {
    setlocale(LC_NUMERIC, "");
    char* endptr;
    double result = strtod(buffer, &endptr);
    clear_buffer(buffer);
    return result;
}

// Function to display an error message
void error_message(char* message) {
    fprintf(stderr, "Error: %s\n", message);
}

// Main function
int main() {
    setlocale(LC_NUMERIC, "");
    char input_buffer[100];
    char* expression;
    int i;
    double result;
    int quit = 0;

    printf("Welcome to the Scientific Calculator!\n");
    printf("Enter an expression or type 'help' for a list of functions.\n");

    // Main loop
    while (!quit) {
        // Clear the input buffer
        clear_buffer(input_buffer);

        // Read input from the user
        fgets(input_buffer, sizeof(input_buffer), stdin);

        // Convert input to lowercase
        for (i = 0; input_buffer[i]!= '\0'; i++) {
            input_buffer[i] = tolower(input_buffer[i]);
        }

        // Check if the user wants to quit
        if (strcmp(input_buffer, "quit") == 0) {
            quit = 1;
            continue;
        }

        // Check if the user wants help
        if (strcmp(input_buffer, "help") == 0) {
            printf("Available functions:\n");
            printf("sin(x)\ncos(x)\ntan(x)\nlog(x)\nln(x)\n");
            continue;
        }

        // Check if the input is a number
        if (strcspn(input_buffer, "+-*/()sin cos tan log ln") == strlen(input_buffer)) {
            result = strtod(input_buffer, &expression);
            printf("Result: %f\n", result);
        } else {
            // Evaluate the expression
            expression = input_buffer;
            result = evaluate_expression(expression);
            printf("Result: %f\n", result);
        }
    }

    return 0;
}