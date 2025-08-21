//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function prototypes
void sanitize_input(char *input, char *output);
int is_valid_email(const char *email);
void get_user_input(char *name, char *email);

int main() {
    char name[MAX_LENGTH];
    char email[MAX_LENGTH];
    char sanitized_name[MAX_LENGTH];
    char sanitized_email[MAX_LENGTH];

    printf("Welcome to the User Input Sanitizer!\n");
    printf("Please enter your name and email address:\n");

    // Get user input
    get_user_input(name, email);

    // Sanitize user input
    sanitize_input(name, sanitized_name);
    sanitize_input(email, sanitized_email);

    // Validate email
    if (!is_valid_email(sanitized_email)) {
        printf("The email address you entered is invalid.\n");
        return 1;
    }

    // Display sanitized input
    printf("Sanitized Name: %s\n", sanitized_name);
    printf("Sanitized Email: %s\n", sanitized_email);

    return 0;
}

// Function to sanitize input by removing harmful characters
void sanitize_input(char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && i < MAX_LENGTH; i++) {
        // Allow only alphabets, numbers, space, dot, dash, and underscore
        if (isalnum(input[i]) || isspace(input[i]) || input[i] == '.' || input[i] == '-' || input[i] == '_') {
            output[j++] = input[i];
        }
    }
    output[j] = '\0';  // Null-terminate the sanitized string
}

// Function to validate email format
int is_valid_email(const char *email) {
    const char *at_sign = strchr(email, '@');
    const char *dot_sign = strrchr(email, '.');

    // Basic validation: Check for presence of @ and . in suitable positions
    return (at_sign != NULL && dot_sign != NULL && at_sign < dot_sign && at_sign > email && dot_sign < email + strlen(email) - 1);
}

// Function to get user input safely
void get_user_input(char *name, char *email) {
    printf("Enter Name: ");
    if (fgets(name, MAX_LENGTH, stdin) != NULL) {
        // Remove newline character from the end, if present
        name[strcspn(name, "\n")] = 0;
    } else {
        fprintf(stderr, "Failed to read name.\n");
        exit(EXIT_FAILURE);
    }

    printf("Enter Email: ");
    if (fgets(email, MAX_LENGTH, stdin) != NULL) {
        // Remove newline character from the end, if present
        email[strcspn(email, "\n")] = 0;
    } else {
        fprintf(stderr, "Failed to read email.\n");
        exit(EXIT_FAILURE);
    }
}