//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function to check if the password meets the strength criteria
int is_strong_password(const char *password) {
    int has_upper = 0;
    int has_lower = 0;
    int has_digit = 0;
    int has_special = 0;
    int length = strlen(password);

    // Check for length
    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        return 0; // Password length is invalid
    }

    // Check character types
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_upper = 1;
        } else if (islower(password[i])) {
            has_lower = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else if (ispunct(password[i])) {
            has_special = 1;
        }
    }

    // Evaluate the strength of the password
    return has_upper && has_lower && has_digit && has_special;
}

// Main program to interact with the user
int main() {
    char password[MAX_LENGTH + 1];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (between %d and %d characters): ", MIN_LENGTH, MAX_LENGTH);
    
    // Read the password from user input
    fgets(password, sizeof(password), stdin);

    // Remove newline character if present
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }

    // Checking the strength of the password
    if (is_strong_password(password)) {
        printf("Your password is strong!\n");
    } else {
        printf("Your password is weak. Please ensure it meets the following criteria:\n");
        printf("- Length should be between %d and %d characters\n", MIN_LENGTH, MAX_LENGTH);
        printf("- Include at least one uppercase letter\n");
        printf("- Include at least one lowercase letter\n");
        printf("- Include at least one digit\n");
        printf("- Include at least one special character (e.g., !@#$%^&*)\n");
    }

    return 0;
}