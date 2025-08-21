//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define USERNAME_MAX_LEN 30
#define EMAIL_MAX_LEN 50
#define SANITIZED_MAX_LEN 100

// Function to sanitize the username
void sanitize_username(const char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && i < USERNAME_MAX_LEN; i++) {
        // Allow alphanumeric characters and underscores
        if (isalnum(input[i]) || input[i] == '_') {
            output[j++] = input[i];
        }
    }
    output[j] = '\0'; // Null-terminate the sanitized string
}

// Function to sanitize the email
void sanitize_email(const char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && i < EMAIL_MAX_LEN; i++) {
        // Allow alphanumeric characters, @, dot and underscores
        if (isalnum(input[i]) || input[i] == '@' || input[i] == '.' || input[i] == '_') {
            output[j++] = input[i];
        }
    }
    output[j] = '\0'; // Null-terminate the sanitized string
}

// Function to check if the email is valid (basic check)
int is_valid_email(const char *email) {
    const char *at_sign = strchr(email, '@');
    if (at_sign && strchr(at_sign, '.')) {
        return 1; // Valid email found
    }
    return 0; // Invalid email
}

int main() {
    char username[USERNAME_MAX_LEN + 1];
    char email[EMAIL_MAX_LEN + 1];
    char sanitized_username[SANITIZED_MAX_LEN + 1];
    char sanitized_email[SANITIZED_MAX_LEN + 1];

    printf("Welcome to Book Haven Registration!\n");
    printf("Please enter a username (max 30 characters): ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = '\0'; // Remove the newline character

    printf("Please enter your email (max 50 characters): ");
    fgets(email, sizeof(email), stdin);
    email[strcspn(email, "\n")] = '\0'; // Remove the newline character

    // Sanitize user inputs
    sanitize_username(username, sanitized_username);
    sanitize_email(email, sanitized_email);

    // Validate email
    if (!is_valid_email(sanitized_email)) {
        printf("Invalid email address. Registration failed.\n");
        return 1; // Exit with error
    }

    // Display the sanitized inputs
    printf("\nRegistration successful!\n");
    printf("Sanitized Username: %s\n", sanitized_username);
    printf("Sanitized Email: %s\n", sanitized_email);

    // Optionally, you could store these sanitized inputs in a database or file here.

    return 0; // Successful end of program
}