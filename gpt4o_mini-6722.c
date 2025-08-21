//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function declarations
bool hasUpperCase(const char *password);
bool hasLowerCase(const char *password);
bool hasDigit(const char *password);
bool hasSpecialChar(const char *password);
bool isValidLength(const char *password);
void checkPasswordStrength(const char *password);

// Main function
int main() {
    char password[MAX_LENGTH + 1];

    printf("Enter a password to check its strength: ");
    fgets(password, sizeof(password), stdin);

    // Remove newline character from fgets
    password[strcspn(password, "\n")] = 0;

    // Check password strength
    checkPasswordStrength(password);

    return 0;
}

// Function to check for uppercase letters
bool hasUpperCase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return true;
        }
        password++;
    }
    return false;
}

// Function to check for lowercase letters
bool hasLowerCase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return true;
        }
        password++;
    }
    return false;
}

// Function to check for digits
bool hasDigit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return true;
        }
        password++;
    }
    return false;
}

// Function to check for special characters
bool hasSpecialChar(const char *password) {
    const char *specialChars = "!@#$%^&*()-_+=<>?[]{}|~`";
    while (*password) {
        if (strchr(specialChars, *password)) {
            return true;
        }
        password++;
    }
    return false;
}

// Function to check for valid length
bool isValidLength(const char *password) {
    size_t len = strlen(password);
    return len >= MIN_LENGTH && len <= MAX_LENGTH;
}

// Function to check the overall password strength
void checkPasswordStrength(const char *password) {
    printf("Checking password strength...\n");

    if (!isValidLength(password)) {
        printf("Error: Password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
        return;
    }
    
    bool upper = hasUpperCase(password);
    bool lower = hasLowerCase(password);
    bool digit = hasDigit(password);
    bool special = hasSpecialChar(password);

    int strengthScore = upper + lower + digit + special;

    if (strengthScore == 4) {
        printf("Your password is Very Strong!\n");
    } else if (strengthScore == 3) {
        printf("Your password is Strong!\n");
    } else if (strengthScore == 2) {
        printf("Your password is Medium!\n");
    } else {
        printf("Your password is Weak! Consider adding more character types.\n");
    }
}