//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 1024

// Function to check if a character is alphanumeric
int is_alphanumeric(char c) {
    return (isalnum(c));
}

// Function to sanitize user input by removing non-alphanumeric characters
void sanitize_input(char* input) {
    int i, j;
    char sanitized_input[MAX_INPUT_SIZE];
    sanitized_input[0] = '\0';

    // Loop through each character in the input string
    for (i = 0; input[i]!= '\0'; i++) {
        // Check if the character is alphanumeric
        if (is_alphanumeric(input[i])) {
            // Append the character to the sanitized input string
            strncat(sanitized_input, &input[i], 1);
        }
    }

    // Copy the sanitized input string to the original input string
    strcpy(input, sanitized_input);
}

// Function to get user input and sanitize it
void get_input(char* prompt, char* input) {
    printf("%s", prompt);
    fgets(input, MAX_INPUT_SIZE, stdin);
    sanitize_input(input);
}

int main() {
    char name[MAX_INPUT_SIZE];
    char message[MAX_INPUT_SIZE];

    // Get user input for their name
    printf("What is your name?\n");
    get_input("", name);
    printf("Hello, %s!\n", name);

    // Get user input for a message
    printf("Enter a message:\n");
    get_input("", message);
    printf("Your message: %s\n", message);

    return 0;
}