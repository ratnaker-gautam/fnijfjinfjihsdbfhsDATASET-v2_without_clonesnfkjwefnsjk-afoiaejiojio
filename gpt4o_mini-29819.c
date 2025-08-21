//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: excited
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define MAX_SANITIZED_SIZE 512

// Function to sanitize input
void sanitize_input(const char *input, char *sanitized) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && j < MAX_SANITIZED_SIZE - 1; i++) {
        if (isalnum(input[i]) || isspace(input[i]) || input[i] == '-') {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string
}

// Function to display the sanitized output
void display_sanitized_output(char *sanitized) {
    printf("\n🎉👏 Here's your sanitized input:\n");
    printf(">>> %s <<<\n", sanitized);
    printf("🎊 Keep it safe and secure! 🎊\n");
}

int main() {
    char user_input[MAX_INPUT_SIZE];
    char sanitized_input[MAX_SANITIZED_SIZE];

    printf("🌟 Welcome to the User Input Sanitizer! 🌟\n");
    printf("Please enter your input (up to 255 characters):\n");

    // Get user input
    fgets(user_input, sizeof(user_input), stdin);
    
    // Remove newline character if present
    user_input[strcspn(user_input, "\n")] = '\0';

    printf("\n🧐 Analyzing your input...\n");

    // Sanitize the user input
    sanitize_input(user_input, sanitized_input);

    // Display the sanitized output
    display_sanitized_output(sanitized_input);

    printf("\n🤖 Thank you for using the User Input Sanitizer!\n");
    printf("Your input has been secured, and we are here to help you stay safe.\n");
    printf("🙌 Have a great day! 🙌\n");

    return 0;
}