//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100

// Function to sanitize input by removing unwanted characters
void sanitize_input(char *input, const char *allowed_chars) {
    char *p = input;
    char *q = input;

    while (*p) {
        if (strchr(allowed_chars, *p) != NULL) {
            *q++ = *p; // Copy only allowed characters
        }
        p++;
    }
    *q = '\0'; // Null-terminate sanitized string
}

// Function to check if the input meets password complexity requirements
int is_valid_password(const char *password) {
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;
    const char *special_chars = "!@#$%^&*()-_+=<>?/|{}[]~";

    for (const char *p = password; *p; p++) {
        if (isupper((unsigned char)*p)) has_upper = 1;
        if (islower((unsigned char)*p)) has_lower = 1;
        if (isdigit((unsigned char)*p)) has_digit = 1;
        if (strchr(special_chars, *p)) has_special = 1;
    }
    return has_upper && has_lower && has_digit && has_special && strlen(password) >= 8;
}

// Main function
int main() {
    char username[MAX_INPUT_LENGTH];
    char password[MAX_INPUT_LENGTH];

    const char *allowed_username_chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.";
    const char *allowed_password_chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()_-+=";

    printf("Enter your username (alphanumeric + _.): ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = 0; // Remove newline character

    // Sanitize username
    sanitize_input(username, allowed_username_chars);
    printf("Sanitized username: %s\n", username);

    printf("Enter your password (min 8 char, at least 1 upper, 1 lower, 1 digit, 1 special): ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0; // Remove newline character

    // Sanitize password
    sanitize_input(password, allowed_password_chars);
    
    // Validate password
    if (is_valid_password(password)) {
        printf("Password is valid and sanitized.\n");
    } else {
        printf("Password does not meet complexity requirements.\n");
    }

    // For demonstration purposes, we won't store the sanitized inputs
    // In a real application, you would continue to process the sanitized username and password securely.
    
    return 0;
}