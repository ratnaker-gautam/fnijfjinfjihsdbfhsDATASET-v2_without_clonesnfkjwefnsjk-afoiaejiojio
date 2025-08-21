//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

// Function prototypes
bool hasUpperCase(const char *password);
bool hasLowerCase(const char *password);
bool hasDigit(const char *password);
bool hasSpecialChar(const char *password);
int passwordStrength(const char *password);

// Main function
int main() {
    char password[100];
    printf("Enter your password (max 99 characters): ");
    scanf("%99s", password);

    int strength = passwordStrength(password);
    switch(strength) {
        case 0:
            printf("Password is Very Weak\n");
            break;
        case 1:
            printf("Password is Weak\n");
            break;
        case 2:
            printf("Password is Fair\n");
            break;
        case 3:
            printf("Password is Strong\n");
            break;
        case 4:
            printf("Password is Very Strong\n");
            break;
        default:
            printf("Unknown Strength\n");
    }

    return 0;
}

// Function to check if password has uppercase letters
bool hasUpperCase(const char *password) {
    while (*password) {
        if (isupper(*password))
            return true;
        password++;
    }
    return false;
}

// Function to check if password has lowercase letters
bool hasLowerCase(const char *password) {
    while (*password) {
        if (islower(*password))
            return true;
        password++;
    }
    return false;
}

// Function to check if password has digits
bool hasDigit(const char *password) {
    while (*password) {
        if (isdigit(*password))
            return true;
        password++;
    }
    return false;
}

// Function to check if password has special characters
bool hasSpecialChar(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/`~";
    while (*password) {
        if (strchr(specialChars, *password))
            return true;
        password++;
    }
    return false;
}

// Function to determine the strength of the password
int passwordStrength(const char *password) {
    int length = strlen(password);
    int strength = 0;

    // Check for length
    if (length >= 8) {
        strength++;
    }
    if (length >= 12) {
        strength++;
    }
    
    // Check for character types
    if (hasUpperCase(password)) {
        strength++;
    }
    if (hasLowerCase(password)) {
        strength++;
    }
    if (hasDigit(password)) {
        strength++;
    }
    if (hasSpecialChar(password)) {
        strength++;
    }

    return strength;
}