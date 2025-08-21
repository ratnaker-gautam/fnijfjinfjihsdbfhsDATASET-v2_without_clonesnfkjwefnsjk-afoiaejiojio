//Falcon-180B DATASET v1.0 Category: Error handling ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
int is_valid_input(char *input);
int is_positive_integer(char *input);
int is_even_integer(int num);
void print_error_message(char *error_message);

// Main function
int main() {
    char input[100];
    int num;

    // Prompt user for input
    printf("Enter a positive even integer: ");
    fgets(input, 100, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Check if input is valid
    if (!is_valid_input(input)) {
        print_error_message("Invalid input. Please enter a positive even integer.\n");
        return 1;
    }

    // Convert input to integer
    num = atoi(input);

    // Check if integer is even
    if (!is_even_integer(num)) {
        print_error_message("Input must be a positive even integer.\n");
        return 1;
    }

    // Output success message
    printf("Input is valid.\n");
    return 0;
}

// Function to check if input is valid
int is_valid_input(char *input) {
    int i;

    // Check if input is empty
    if (input[0] == '\0') {
        return 0;
    }

    // Check if input contains only whitespace
    for (i = 0; input[i]!= '\0'; i++) {
        if (!isspace(input[i])) {
            return 1;
        }
    }

    return 0;
}

// Function to check if input is a positive integer
int is_positive_integer(char *input) {
    int i;

    // Check if input is empty
    if (input[0] == '\0') {
        return 0;
    }

    // Check if input contains only digits
    for (i = 0; input[i]!= '\0'; i++) {
        if (!isdigit(input[i])) {
            return 0;
        }
    }

    return 1;
}

// Function to check if integer is even
int is_even_integer(int num) {
    if (num % 2 == 0) {
        return 1;
    } else {
        return 0;
    }
}

// Function to print error message
void print_error_message(char *error_message) {
    printf("Error: %s\n", error_message);
}