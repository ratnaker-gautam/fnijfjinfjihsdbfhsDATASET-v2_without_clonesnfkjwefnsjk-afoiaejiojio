//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: calm
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

bool hasUppercase(const char *password) {
    while (*password) {
        if (isupper(*password))
            return true;
        password++;
    }
    return false;
}

bool hasLowercase(const char *password) {
    while (*password) {
        if (islower(*password))
            return true;
        password++;
    }
    return false;
}

bool hasDigit(const char *password) {
    while (*password) {
        if (isdigit(*password))
            return true;
        password++;
    }
    return false;
}

bool hasSpecialChar(const char *password) {
    const char specialChars[] = "!@#$%^&*()-_=+[]{};:,.<>?/|`~";
    while (*password) {
        if (strchr(specialChars, *password))
            return true;
        password++;
    }
    return false;
}

bool isCommonPassword(const char *password) {
    const char *commonPasswords[] = {
        "password", "123456", "123456789", "12345678",
        "12345", "1234567", "qwerty", "abc123", "letmein"
    };
    size_t numberOfCommonPasswords = sizeof(commonPasswords) / sizeof(commonPasswords[0]);
    
    for (size_t i = 0; i < numberOfCommonPasswords; i++) {
        if (strcasecmp(password, commonPasswords[i]) == 0) {
            return true;
        }
    }
    return false;
}

bool isSequential(const char *password) {
    for (int i = 0; i < (int)strlen(password) - 1; i++) {
        if (password[i] + 1 == password[i + 1] || password[i] - 1 == password[i + 1]) {
            return true;
        }
    }
    return false;
}

int evaluatePasswordStrength(const char *password) {
    if (strlen(password) < MIN_LENGTH || strlen(password) > MAX_LENGTH) {
        return 0; // Length issue
    }
    if (isCommonPassword(password)) {
        return 1; // Too common
    }
    if (isSequential(password)) {
        return 2; // Sequential characters
    }
    if (!(hasUppercase(password) && hasLowercase(password) && hasDigit(password) && hasSpecialChar(password))) {
        return 3; // Missing required character types
    }
    return 4; // Strong password
}

void printStrengthMessage(int strength) {
    switch(strength) {
        case 0:
            printf("Password must be between %d and %d characters.\n", MIN_LENGTH, MAX_LENGTH);
            break;
        case 1:
            printf("Password is too common. Please choose a different password.\n");
            break;
        case 2:
            printf("Password contains sequential characters, which is not recommended.\n");
            break;
        case 3:
            printf("Password is missing one or more required character types: uppercase, lowercase, digit, special character.\n");
            break;
        case 4:
            printf("Password is strong! Well done.\n");
            break;
        default:
            printf("An unexpected error occurred.\n");
    }
}

int main() {
    char password[MAX_LENGTH + 1]; // Buffer for the password input

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from fgets
    password[strcspn(password, "\n")] = '\0';

    int strength = evaluatePasswordStrength(password);
    printStrengthMessage(strength);

    return 0;
}