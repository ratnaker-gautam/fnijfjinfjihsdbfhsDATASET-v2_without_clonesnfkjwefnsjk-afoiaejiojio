//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: safe
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function to check the strength of the password
const char* checkPasswordStrength(const char *password) {
    int length = strlen(password);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSymbol = 0;

    // Check for password length and character types
    if (length < 8) {
        return "Weak: Password must be at least 8 characters long.";
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUpper = 1;
        } else if (islower(password[i])) {
            hasLower = 1;
        } else if (isdigit(password[i])) {
            hasDigit = 1;
        } else if (ispunct(password[i])) {
            hasSymbol = 1;
        }
    }

    // Determine the password strength
    if (hasUpper && hasLower && hasDigit && hasSymbol) {
        return "Strong: The password is very strong.";
    } else if ((hasUpper + hasLower + hasDigit + hasSymbol) >= 3) {
        return "Medium: The password is moderately strong.";
    } else {
        return "Weak: The password requires more complexity.";
    }
}

// Function to get password input securely
void getPassword(char *password, int maxLength) {
    printf("Enter your password: ");
    fgets(password, maxLength, stdin);

    // Remove the newline character from the input
    password[strcspn(password, "\n")] = 0;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("=== Password Strength Checker ===\n");

    getPassword(password, MAX_PASSWORD_LENGTH);

    const char* strengthFeedback = checkPasswordStrength(password);
    printf("%s\n", strengthFeedback);

    return 0;
}