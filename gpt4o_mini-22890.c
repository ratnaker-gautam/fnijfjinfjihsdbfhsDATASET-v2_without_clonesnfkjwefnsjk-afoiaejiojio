//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to check password strength
void checkPasswordStrength(const char *password) {
    int length = strlen(password);
    int upper = 0, lower = 0, digit = 0, special = 0;

    // Check each character in the password
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            upper++;
        } else if (islower(password[i])) {
            lower++;
        } else if (isdigit(password[i])) {
            digit++;
        } else if (ispunct(password[i])) {
            special++;
        }
    }

    // Feedback on password strength
    printf("Password Analysis:\n");
    printf("Length: %d\n", length);
    printf("Uppercase Letters: %d\n", upper);
    printf("Lowercase Letters: %d\n", lower);
    printf("Digits: %d\n", digit);
    printf("Special Characters: %d\n", special);

    // Determine strength based on criteria
    if (length >= 8 && upper > 0 && lower > 0 && digit > 0 && special > 0) {
        printf("Your password is strong!\n");
    } else if (length >= 6 && ((upper > 0 && lower > 0) || (digit > 0 && special > 0))) {
        printf("Your password is medium strength.\n");
    } else {
        printf("Your password is weak. Please consider making it stronger.\n");
    }
}

// Main function to drive the program
int main() {
    char password[MAX_LENGTH];

    // Prompting the user for password input
    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (max %d characters): ", MAX_LENGTH - 1);
    fgets(password, MAX_LENGTH, stdin);

    // Remove newline character if present
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }

    // Check password strength
    checkPasswordStrength(password);

    return 0;
}