//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function declarations
int checkPasswordStrength(const char *password);
void printStrength(int strength);

// Main function
int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (max %d characters): ", MAX_PASSWORD_LENGTH - 1);
    
    // Read the password securely
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    // Removing trailing newline character if exists
    password[strcspn(password, "\n")] = '\0';

    int strength = checkPasswordStrength(password);
    printStrength(strength);

    return 0;
}

// Function to check password strength
int checkPasswordStrength(const char *password) {
    int length = strlen(password);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;
    int strength = 0;

    if (length >= 8) {
        strength += 1; // Base strength for length
    }
    if (length >= 12) {
        strength += 1; // Additional strength for longer passwords
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUpper = 1;
        } else if (islower(password[i])) {
            hasLower = 1;
        } else if (isdigit(password[i])) {
            hasDigit = 1;
        } else {
            hasSpecial = 1; // Any character that is not alphanumeric
        }
    }

    strength += hasUpper + hasLower + hasDigit + hasSpecial; // Sum characteristics

    return strength;
}

// Function to print password strength feedback
void printStrength(int strength) {
    switch (strength) {
        case 0:
            printf("Password is very weak. Please consider using a mixture of characters.\n");
            break;
        case 1:
            printf("Password is weak. Consider adding uppercase letters, digits, and symbols.\n");
            break;
        case 2:
            printf("Password is fair. Keep improving with additional character types.\n");
            break;
        case 3:
            printf("Password is strong. Nice job!\n");
            break;
        case 4:
            printf("Password is very strong. You must be a security expert!\n");
            break;
        default:
            printf("Password strength calculation error.\n");
            break;
    }
}