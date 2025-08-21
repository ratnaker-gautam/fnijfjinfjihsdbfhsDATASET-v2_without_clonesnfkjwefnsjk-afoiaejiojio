//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: expert-level
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100
#define WEAK_PASSWORDS_COUNT 5

// Function to check for weak passwords
int isWeakPassword(char *password) {
    const char *weak_passwords[WEAK_PASSWORDS_COUNT] = {
        "password", "123456", "12345678", "qwerty", "abc123"
    };

    for (int i = 0; i < WEAK_PASSWORDS_COUNT; i++) {
        if (strcmp(password, weak_passwords[i]) == 0) {
            return 1; // Password is weak
        }
    }
    return 0; // Password is not weak
}

// Function to calculate password strength
const char* passwordStrength(char *password) {
    int length = strlen(password);
    int hasUppercase = 0, hasLowercase = 0, hasDigit = 0, hasSpecial = 0;

    // Define a set of special characters
    const char *special_characters = "!@#$%^&*()-_=+[]{};:,.<>?";

    // Check each character in the password
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUppercase = 1;
        } else if (islower(password[i])) {
            hasLowercase = 1;
        } else if (isdigit(password[i])) {
            hasDigit = 1;
        } else if (strchr(special_characters, password[i])) {
            hasSpecial = 1;
        }
    }

    // Evaluate password strength based on the criteria
    if (length < 8 || isWeakPassword(password)) {
        return "Weak: Your password is too short or too common.";
    } else if (hasUppercase && hasLowercase && hasDigit && hasSpecial) {
        return "Strong: Your password is strong.";
    } else if ((hasUppercase || hasLowercase) && (hasDigit || hasSpecial)) {
        return "Moderate: Your password is moderate.";
    } else {
        return "Weak: Missing some character types.";
    }
}

// Main function
int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    
    // Remove newline character from the input
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }

    const char *strength = passwordStrength(password);
    printf("%s\n", strength);

    return 0;
}