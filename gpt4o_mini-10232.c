//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function Prototypes
int isLongEnough(char* password);
int hasUppercase(char* password);
int hasLowercase(char* password);
int hasDigit(char* password);
int hasSpecialChar(char* password);
int isCommonPassword(char* password);
void checkPasswordStrength(char* password);
void displayStrengthMessage(int strengthLevel);
void promptUserForPassword(char* password, int maxLength);

// Main function
int main() {
    char password[100];

    // Prompt user for a password
    promptUserForPassword(password, 100);
    
    // Check password strength
    checkPasswordStrength(password);

    return 0;
}

// Function to prompt the user for a password
void promptUserForPassword(char* password, int maxLength) {
    printf("Enter your password (max length %d characters): ", maxLength - 1);
    fgets(password, maxLength, stdin);
    
    // Remove newline character from string if present
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }
}

// Function to check if the password is long enough
int isLongEnough(char* password) {
    return strlen(password) >= 8; // Minimum length 8 characters
}

// Function to check if the password has at least one uppercase letter
int hasUppercase(char* password) {
    for (int i = 0; password[i]; i++) {
        if (isupper(password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check if the password has at least one lowercase letter
int hasLowercase(char* password) {
    for (int i = 0; password[i]; i++) {
        if (islower(password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check if the password has at least one digit
int hasDigit(char* password) {
    for (int i = 0; password[i]; i++) {
        if (isdigit(password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check if the password has at least one special character
int hasSpecialChar(char* password) {
    const char* specialChars = "!@#$%^&*()-_=+[]{}|;:',.<>?/`~";
    for (int i = 0; password[i]; i++) {
        if (strchr(specialChars, password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check if the password is a commonly used password
int isCommonPassword(char* password) {
    const char* commonPasswords[] = {
        "123456", "password", "123456789", "12345678", "12345", "1234567", 
        "qwerty", "abc123", "football", "monkey", "letmein", "swimming", 
        "iloveyou", "admin", "welcome", "starwars", NULL
    };

    for (int i = 0; commonPasswords[i] != NULL; i++) {
        if (strcmp(password, commonPasswords[i]) == 0) {
            return 1; // Found a common password match
        }
    }
    return 0;
}

// Function to check password strength and provide feedback
void checkPasswordStrength(char* password) {
    int strengthLevel = 0;

    if (isLongEnough(password)) strengthLevel++;
    if (hasUppercase(password)) strengthLevel++;
    if (hasLowercase(password)) strengthLevel++;
    if (hasDigit(password)) strengthLevel++;
    if (hasSpecialChar(password)) strengthLevel++;

    if (isCommonPassword(password)) {
        printf("Warning: Your password is common and easily guessable!\n");
        return;
    }

    displayStrengthMessage(strengthLevel);
}

// Function to display strength message based on strength level
void displayStrengthMessage(int strengthLevel) {
    switch (strengthLevel) {
        case 0:
        case 1:
            printf("Password strength: Very Weak\n");
            break;
        case 2:
            printf("Password strength: Weak\n");
            break;
        case 3:
            printf("Password strength: Fair\n");
            break;
        case 4:
            printf("Password strength: Strong\n");
            break;
        case 5:
            printf("Password strength: Very Strong\n");
            break;
        default:
            printf("Error: Unrecognized password strength level.\n");
            break;
    }
}