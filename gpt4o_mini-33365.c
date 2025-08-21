//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 1024
#define MAX_USERNAME_LENGTH 50
#define MAX_PASSWORD_LENGTH 50

// Function to sanitize input by removing special characters
void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_LENGTH] = {0};
    int index = 0;

    for (int i = 0; i < strlen(input); i++) {
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized[index++] = input[i];
        }
    }
    sanitized[index] = '\0';

    // Copy sanitized input back to the original
    strncpy(input, sanitized, MAX_INPUT_LENGTH);
}

// Function to validate username and password
int validate_credentials(const char *username, const char *password) {
    // Check length constraints
    if (strlen(username) < 3 || strlen(username) > MAX_USERNAME_LENGTH) {
        printf("Error: Username must be between 3 and %d characters.\n", MAX_USERNAME_LENGTH);
        return 0;
    }
    if (strlen(password) < 6 || strlen(password) > MAX_PASSWORD_LENGTH) {
        printf("Error: Password must be between 6 and %d characters.\n", MAX_PASSWORD_LENGTH);
        return 0;
    }
    return 1;
}

int main() {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];

    // Input Username
    printf("Enter your username: ");
    if (fgets(username, sizeof(username), stdin) == NULL) {
        printf("Failed to read username.\n");
        return 1;
    }
    // Remove newline character
    username[strcspn(username, "\n")] = 0;
    sanitize_input(username);

    // Input Password
    printf("Enter your password: ");
    if (fgets(password, sizeof(password), stdin) == NULL) {
        printf("Failed to read password.\n");
        return 1;
    }
    // Remove newline character
    password[strcspn(password, "\n")] = 0;
    sanitize_input(password);

    // Validate the sanitized input
    if (!validate_credentials(username, password)) {
        return 1;
    }

    printf("User registration successful!\n");
    printf("Username: %s\n", username);
    printf("Password: %s\n", password);

    return 0;
}