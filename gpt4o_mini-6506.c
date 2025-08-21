//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 256

// Function to sanitize the input by removing dangerous characters
void sanitize_input(char *input) {
    char sanitized[BUFFER_SIZE];
    int j = 0;

    for (int i = 0; input[i] != '\0' && i < BUFFER_SIZE; ++i) {
        if (isalnum(input[i]) || isspace(input[i])) { // allow alphanumerics and spaces
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // Null-terminate the string
    strncpy(input, sanitized, BUFFER_SIZE); // Copy sanitized input back
}

// Function to prompt the user for input
void get_user_input(char *buffer, const char *prompt) {
    printf("%s", prompt);
    if (fgets(buffer, BUFFER_SIZE, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0'; // Remove newline character
        sanitize_input(buffer); // Sanitize input
    } 
}

int main() {
    char user_input[BUFFER_SIZE] = "";
    
    printf("Welcome to the inquisitive input sanitizer program!\n");

    // Ask the user for their name
    get_user_input(user_input, "What is your name? ");
    printf("Hello, %s! Let me ask you a few questions.\n", user_input);

    // Ask for favorite color
    get_user_input(user_input, "What's your favorite color? ");
    printf("That's interesting! %s is a lovely color.\n", user_input);

    // Ask for favorite food
    get_user_input(user_input, "What is your favorite food? ");
    printf("Yum! I also enjoy %s from time to time.\n", user_input);

    // Ask for favorite activity
    get_user_input(user_input, "What activity do you enjoy most in your free time? ");
    printf("That sounds fun! I wish I could enjoy %s too.\n", user_input);
    
    // Ask a hypothetical question
    get_user_input(user_input, "If you could travel anywhere in the world, where would you go? ");
    printf("Wow! %s sounds like an amazing place to visit!\n", user_input);

    // Final thoughts
    get_user_input(user_input, "What are your thoughts on programming? ");
    printf("Your insight on programming, '%s', is very enlightening!\n", user_input);

    printf("Thank you for sharing, and have a great day!\n");

    return 0;
}