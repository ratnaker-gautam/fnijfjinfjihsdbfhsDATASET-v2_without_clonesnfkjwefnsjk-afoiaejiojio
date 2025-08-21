//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function declarations
void checkPasswordStrength(const char *password);
int hasUppercase(const char *password);
int hasLowercase(const char *password);
int hasDigit(const char *password);
int hasSpecialChar(const char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (up to %d characters):\n", MAX_PASSWORD_LENGTH - 1);
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    password[strcspn(password, "\n")] = '\0'; // Remove newline character

    checkPasswordStrength(password);
    
    return 0;
}

void checkPasswordStrength(const char *password) {
    int length = strlen(password);
    int strengthScore = 0;

    // Check password length
    if (length >= 8) {
        strengthScore++;
    } else {
        printf("Your password is too short! (minimum 8 characters)\n");
    }

    // Check for uppercase letters
    if (hasUppercase(password)) {
        strengthScore++;
    } else {
        printf("Add at least one uppercase letter (A-Z).\n");
    }

    // Check for lowercase letters
    if (hasLowercase(password)) {
        strengthScore++;
    } else {
        printf("Add at least one lowercase letter (a-z).\n");
    }

    // Check for digits
    if (hasDigit(password)) {
        strengthScore++;
    } else {
        printf("Add at least one digit (0-9).\n");
    }

    // Check for special characters
    if (hasSpecialChar(password)) {
        strengthScore++;
    } else {
        printf("Add at least one special character (e.g., !@#$%^&*).\n");
    }

    // Determine password strength
    switch (strengthScore) {
        case 5:
            printf("Your password is very strong!\n");
            break;
        case 4:
            printf("Your password is strong!\n");
            break;
        case 3:
            printf("Your password is moderate.\n");
            break;
        case 2:
        case 1:
            printf("Your password is weak. Consider improving it.\n");
            break;
        default:
            printf("Your password is extremely weak. Please create a new one.\n");
            break;
    }
}

// Function to check if password has uppercase letters
int hasUppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check if password has lowercase letters
int hasLowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check if password has digits
int hasDigit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check if password has special characters
int hasSpecialChar(const char *password) {
    const char *specialChars = "!@#$%^&*()_+-=[]{}|;:,.<>?";
    while (*password) {
        if (strchr(specialChars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}