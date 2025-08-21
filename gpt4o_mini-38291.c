//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: random
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
int isStrongPassword(const char *password);
int hasUpperCase(const char *password);
int hasLowerCase(const char *password);
int hasDigit(const char *password);
int hasSpecialChar(const char *password);
void printStrengthMessage(int strengthLevel);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (up to %d characters): \n", MAX_PASSWORD_LENGTH - 1);
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    // Remove newline character from the input
    password[strcspn(password, "\n")] = 0;

    // Check the strength of the password
    int strengthLevel = isStrongPassword(password);
    printStrengthMessage(strengthLevel);

    return 0;
}

// Function to evaluate the strength of a password
int isStrongPassword(const char *password) {
    int length = strlen(password);
    if (length < 8) {
        return 0; // Too short
    }

    int upper = hasUpperCase(password);
    int lower = hasLowerCase(password);
    int digit = hasDigit(password);
    int special = hasSpecialChar(password);

    // Count how many character types are present
    int charTypes = upper + lower + digit + special;

    // Determine strength level
    if (charTypes == 4) {
        return 3; // Strong
    } else if (charTypes == 3) {
        return 2; // Medium
    } else {
        return 1; // Weak
    }
}

// Function to check for uppercase letters
int hasUpperCase(const char *password) {
    while (*password) {
        if (isupper((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check for lowercase letters
int hasLowerCase(const char *password) {
    while (*password) {
        if (islower((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check for digits
int hasDigit(const char *password) {
    while (*password) {
        if (isdigit((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check for special characters
int hasSpecialChar(const char *password) {
    const char *specialChars = "!@#$%^&*()_+-=[]{}|;:',.<>?";
    while (*password) {
        if (strchr(specialChars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to print a message based on strength level
void printStrengthMessage(int strengthLevel) {
    switch (strengthLevel) {
        case 3:
            printf("Your password is strong! Great job!\n");
            break;
        case 2:
            printf("Your password is medium. Consider making it stronger by adding more character types.\n");
            break;
        case 1:
            printf("Your password is weak. Please choose a password with at least 8 characters, including upper and lower case letters, digits, and special characters.\n");
            break;
        default:
            printf("Something went wrong! Please, try again.\n");
            break;
    }
}