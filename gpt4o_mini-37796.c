//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

int isStrongPassword(const char *password) {
    int length = strlen(password);

    // Check if password length is within the required range
    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        printf("Password must be between %d and %d characters.\n", MIN_LENGTH, MAX_LENGTH);
        return 0;
    }

    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;
    const char *specialCharacters = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/";

    // Check for character types
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUpper = 1;
        } else if (islower(password[i])) {
            hasLower = 1;
        } else if (isdigit(password[i])) {
            hasDigit = 1;
        } else if (strchr(specialCharacters, password[i])) {
            hasSpecial = 1;
        }
    }

    // Evaluate password strength based on character type presence
    if (!hasUpper) {
        printf("Password must contain at least one uppercase letter.\n");
    }
    if (!hasLower) {
        printf("Password must contain at least one lowercase letter.\n");
    }
    if (!hasDigit) {
        printf("Password must contain at least one digit.\n");
    }
    if (!hasSpecial) {
        printf("Password must contain at least one special character.\n");
    }

    // Return strength status
    return hasUpper && hasLower && hasDigit && hasSpecial;
}

int main() {
    char password[MAX_LENGTH + 1]; // +1 for null terminator

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (8-20 characters long): ");
    
    // Get password input from the user
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0; // Remove newline character

    // Check and report password strength
    if (isStrongPassword(password)) {
        printf("Your password is strong!\n");
    } else {
        printf("Your password is weak. Please strengthen it.\n");
    }

    return 0;
}