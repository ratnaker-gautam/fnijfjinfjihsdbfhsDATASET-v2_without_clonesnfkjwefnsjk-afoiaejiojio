//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_INPUT_SIZE 256

// Cheerful Sanitizer function to remove any unwanted characters
void sanitize_input(char *input) {
    int i = 0, j = 0;

    // Allocate memory for sanitized_input
    char sanitized_input[MAX_INPUT_SIZE];

    // Iterate through input string
    while (input[i] != '\0') {
        // Check if character is alphanumeric or space
        if (isalnum(input[i]) || input[i] == ' ') {
            sanitized_input[j] = input[i];
            j++;
        }

        i++;
    }

    // Null terminate sanitized_input
    sanitized_input[j] = '\0';

    // Copy sanitized_input back to original input
    strncpy(input, sanitized_input, MAX_INPUT_SIZE);
}

int main(void) {
    char user_input[MAX_INPUT_SIZE];

    printf("\nHello there! Welcome to the Cheerful Sanitizer!\n");
    printf("We'll make sure your user input is squeaky clean and ready for use!\n");
    printf("Go ahead and type something naughty, but we'll turn it nice!\n");
    printf("Input: ");

    // Read user input
    fgets(user_input, MAX_INPUT_SIZE, stdin);

    // Sanitize user input
    sanitize_input(user_input);

    // Display sanitized user input
    printf("Sanitized Input: %s\n", user_input);

    // Free memory allocated to sanitized_input
    // (Not necessary in this case as stack memory is used)
    // free(sanitized_input);

    return EXIT_SUCCESS;
}