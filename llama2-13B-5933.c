//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_INPUT_LEN 100
#define MAX_ERROR_MSG 100

// Function to check if the input is valid
bool is_valid_input(char *input) {
    // Check if the input is empty
    if (strlen(input) == 0) {
        return false;
    }

    // Check if the input contains only alphanumeric characters
    for (int i = 0; input[i] != '\0'; i++) {
        if (!isalnum(input[i])) {
            return false;
        }
    }

    return true;
}

// Function to handle errors
void handle_error(char *input, char *error_msg) {
    printf("Error: %s\n", error_msg);
    // Display the error message and exit the program
    exit(EXIT_FAILURE);
}

int main() {
    // Declare variables to store the input and error message
    char input[MAX_INPUT_LEN];
    char error_msg[MAX_ERROR_MSG];

    // Ask the user for input
    printf("Enter your name: ");
    fgets(input, MAX_INPUT_LEN, stdin);

    // Check if the input is valid
    if (!is_valid_input(input)) {
        // If the input is not valid, display an error message
        strcpy(error_msg, "Invalid input. Please enter a name with only alphanumeric characters.");
        handle_error(input, error_msg);
    }

    // Do something with the valid input
    printf("Your name is: %s\n", input);

    return 0;
}