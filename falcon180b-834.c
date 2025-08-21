//Falcon-180B DATASET v1.0 Category: Error handling ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/* Define the maximum length of a string */
#define MAX_STRING_LENGTH 100

/* Function prototype */
void read_input(char* input);
bool is_valid_input(char* input);
void print_error(char* error_message);
void print_success(char* success_message);

int main() {
    char input[MAX_STRING_LENGTH];
    bool valid_input = false;

    /* Prompt the user to enter a string */
    printf("Enter a string: ");

    /* Read the input from the user */
    read_input(input);

    /* Check if the input is valid */
    valid_input = is_valid_input(input);

    if (valid_input) {
        /* Print a success message */
        printf("The input is valid.\n");
    } else {
        /* Print an error message */
        printf("The input is invalid.\n");
    }

    return 0;
}

/* Read a string from the user */
void read_input(char* input) {
    fgets(input, MAX_STRING_LENGTH, stdin);

    /* Remove the newline character from the input */
    input[strcspn(input, "\n")] = '\0';
}

/* Check if the input is valid */
bool is_valid_input(char* input) {
    /* Check if the string is empty */
    if (input[0] == '\0') {
        return false;
    }

    /* Check if the string contains only letters */
    for (int i = 0; input[i]!= '\0'; i++) {
        if (!isalpha(input[i])) {
            return false;
        }
    }

    return true;
}

/* Print an error message */
void print_error(char* error_message) {
    printf("Error: %s\n", error_message);
}

/* Print a success message */
void print_success(char* success_message) {
    printf("Success: %s\n", success_message);
}