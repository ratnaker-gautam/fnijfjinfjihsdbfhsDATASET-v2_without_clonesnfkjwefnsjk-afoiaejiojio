//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 50

// Function prototypes
int is_valid_username(const char *username);
int is_valid_password(const char *password);
void sanitize_input(char *input);

// Main function
int main() {
    char username[MAX_LENGTH];
    char password[MAX_LENGTH];
    
    // Input Username
    printf("Enter a username (alphanumeric, 3-20 characters): ");
    fgets(username, sizeof(username), stdin);
    sanitize_input(username);
    
    // Validate Username
    if (!is_valid_username(username)) {
        printf("Invalid username! It must be alphanumeric and 3-20 characters long.\n");
        return 1;
    }
    
    // Input Password
    printf("Enter a password (at least 8 characters, must include letters and numbers): ");
    fgets(password, sizeof(password), stdin);
    sanitize_input(password);
    
    // Validate Password
    if (!is_valid_password(password)) {
        printf("Invalid password! It must be at least 8 characters long and contain both letters and numbers.\n");
        return 1;
    }
    
    // Output Sanitized Inputs
    printf("Sanitized Username: %s\n", username);
    printf("Sanitized Password: %s\n", password);

    return 0;
}

// Function to sanitize input by removing newline characters
void sanitize_input(char *input) {
    size_t length = strlen(input);
    if (length > 0 && input[length - 1] == '\n') {
        input[length - 1] = '\0';
    }
}

// Function to validate the username
int is_valid_username(const char *username) {
    int length = strlen(username);
    if (length < 3 || length > 20) {
        return 0;
    }

    for (int i = 0; i < length; i++) {
        if (!isalnum(username[i])) {
            return 0;
        }
    }
    return 1;
}

// Function to validate the password
int is_valid_password(const char *password) {
    int length = strlen(password);
    if (length < 8) {
        return 0;
    }

    int has_letter = 0;
    int has_digit = 0;

    for (int i = 0; i < length; i++) {
        if (isalpha(password[i])) {
            has_letter = 1;
        }
        if (isdigit(password[i])) {
            has_digit = 1;
        }
    }

    return has_letter && has_digit;
}