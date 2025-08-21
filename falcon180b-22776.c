//Falcon-180B DATASET v1.0 Category: Error handling ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Define a maximum size for strings
#define MAX_STRING_SIZE 100

// Function prototypes
void print_error_message(const char* message);
bool is_valid_integer(const char* string);
int get_integer_value(const char* string);

// Main function
int main() {
    char input_string[MAX_STRING_SIZE];
    int integer_value;

    // Prompt the user for input
    printf("Enter an integer: ");
    fgets(input_string, MAX_STRING_SIZE, stdin);

    // Remove the newline character from the input string
    input_string[strcspn(input_string, "\n")] = '\0';

    // Check if the input string is a valid integer
    if (!is_valid_integer(input_string)) {
        print_error_message("Invalid input. Please enter an integer.");
        return 1; // Exit with error code
    }

    // Convert the input string to an integer
    integer_value = get_integer_value(input_string);

    // Print the integer value
    printf("The integer value is: %d\n", integer_value);

    return 0; // Exit with success code
}

// Function to print an error message
void print_error_message(const char* message) {
    fprintf(stderr, "Error: %s\n", message);
}

// Function to check if a string is a valid integer
bool is_valid_integer(const char* string) {
    int i;
    for (i = 0; i < strlen(string); i++) {
        if (!isdigit(string[i])) {
            return false; // Invalid character found
        }
    }
    return true; // All characters are digits
}

// Function to convert a string to an integer
int get_integer_value(const char* string) {
    return atoi(string);
}