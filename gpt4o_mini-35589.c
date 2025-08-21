//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

// Constants for password strength criteria
#define MIN_LENGTH 8
#define MIN_UPPERCASE 1
#define MIN_LOWERCASE 1
#define MIN_DIGIT 1
#define MIN_SPECIAL 1

// Function declarations
bool hasUpperCase(const char *password);
bool hasLowerCase(const char *password);
bool hasDigit(const char *password);
bool hasSpecialChar(const char *password);
void checkPasswordStrength(const char *password);

int main() {
    char password[256];

    // Get user input
    printf("Enter a password to check its strength: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from input if it exists
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }

    // Check password strength
    checkPasswordStrength(password);

    return 0;
}

// Function to check if the password contains at least one uppercase letter
bool hasUpperCase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return true;
        }
        password++;
    }
    return false;
}

// Function to check if the password contains at least one lowercase letter
bool hasLowerCase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return true;
        }
        password++;
    }
    return false;
}

// Function to check if the password contains at least one digit
bool hasDigit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return true;
        }
        password++;
    }
    return false;
}

// Function to check if the password contains at least one special character
bool hasSpecialChar(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{};:'\"\\|,.<>?/`~";
    while (*password) {
        if (strchr(specialChars, *password)) {
            return true;
        }
        password++;
    }
    return false;
}

// Function to evaluate and print the password strength
void checkPasswordStrength(const char *password) {
    int score = 0;
    
    // Check password length
    if (strlen(password) >= MIN_LENGTH) {
        score++;
    }
    
    // Check for different character types
    if (hasUpperCase(password)) score++;
    if (hasLowerCase(password)) score++;
    if (hasDigit(password)) score++;
    if (hasSpecialChar(password)) score++;
    
    // Determine and print the strength of the password
    printf("\nPassword Strength: ");
    switch (score) {
        case 1:
            printf("Very Weak. Consider adding more characters.\n");
            break;
        case 2:
            printf("Weak. Try including a mix of character types.\n");
            break;
        case 3:
            printf("Moderate. Good, but could be stronger!\n");
            break;
        case 4:
            printf("Strong! Your password is secure.\n");
            break;
        default:
            printf("Very Weak. You need to improve your password significantly!\n");
    }
}