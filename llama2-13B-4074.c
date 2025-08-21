//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to handle errors
void handle_error(const char *message) {
    printf("Error: %s\n", message);
    // Print the error message in a red font
    printf("\033[31m%s\033[0m\n", message);
    // Add some extra information to the error message
    printf("Please check the input values and try again.\n");
    // Exit the program with an error code
    exit(EXIT_FAILURE);
}

int main() {
    // Declare variables to store user input
    int user_input;
    char user_name[50];

    // Ask the user for their name
    printf("What is your name? ");
    fgets(user_name, sizeof(user_name), stdin);

    // Try to convert the user's name to uppercase
    user_name[0] = toupper(user_name[0]);

    // Check if the user's name is empty
    if (strlen(user_name) == 0) {
        handle_error("Please enter a valid name.");
    }

    // Check if the user's name is too long
    if (strlen(user_name) > 50) {
        handle_error("Your name is too long. Please enter a name with at most 50 characters.");
    }

    // Try to parse the user's input as an integer
    user_input = atoi(user_name);

    // Check if the user's input is a valid integer
    if (user_input == 0) {
        handle_error("Please enter a valid integer.");
    }

    // Print a success message
    printf("Hello, %s!\n", user_name);

    return 0;
}