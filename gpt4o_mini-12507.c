//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

// Function prototypes
void display_header();
void get_user_input(char *input_buffer);
void sanitize_input(char *input_buffer, char *cleaned_buffer);
void display_result(const char *cleaned_buffer);

int main() {
    char user_input[MAX_INPUT_SIZE];
    char sanitized_input[MAX_INPUT_SIZE];

    // Display cheerful header
    display_header();

    // Get user input
    get_user_input(user_input);

    // Sanitize the input
    sanitize_input(user_input, sanitized_input);

    // Display the result
    display_result(sanitized_input);

    return 0;
}

// Function to display a cheerful header
void display_header() {
    printf("🎉 Welcome to the Cheerful C Input Sanitizer! 🎉\n");
    printf("Let's make sure your words are all tidy and neat!\n");
    printf("---------------------------------------------------\n\n");
}

// Function to get user input
void get_user_input(char *input_buffer) {
    printf("Please enter a delightful message: ");
    fgets(input_buffer, MAX_INPUT_SIZE, stdin);

    // Remove the newline character if it exists
    size_t length = strlen(input_buffer);
    if (length > 0 && input_buffer[length - 1] == '\n') {
        input_buffer[length - 1] = '\0';
    }
}

// Function to sanitize the input
void sanitize_input(char *input_buffer, char *cleaned_buffer) {
    printf("\n🧼 Scrubbing your input clean...\n");
    
    int j = 0;
    for (int i = 0; input_buffer[i] != '\0'; i++) {
        // Only allow alphanumeric characters and spaces
        if (isalnum(input_buffer[i]) || isspace(input_buffer[i])) {
            cleaned_buffer[j++] = input_buffer[i];
        }
    }
    cleaned_buffer[j] = '\0'; // Null-terminate the cleaned string
}

// Function to display the sanitized result
void display_result(const char *cleaned_buffer) {
    printf("\n✨ Your sanitized message is ready to shine! ✨\n");
    printf("Here it is: \"%s\"\n", cleaned_buffer);

    // Cheerful closing message
    printf("Thank you for using the Cheerful C Input Sanitizer! 🎈\n");
    printf("Have a fantastic day! 😊\n");
}