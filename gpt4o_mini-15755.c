//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: decentralized
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function declarations
int isLengthValid(const char *password);
int hasUppercase(const char *password);
int hasLowercase(const char *password);
int hasDigit(const char *password);
int hasSpecialChar(const char *password);
int isPasswordStrong(const char *password);
void printPasswordStrength(const char *password);

int main() {
    char password[256];

    // Instructions for the user
    printf("Welcome to the Decentralized Password Strength Checker!\n\n");
    printf("Please enter your password (8-20 characters): ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from fgets
    password[strcspn(password, "\n")] = 0;

    printPasswordStrength(password);
    
    return 0;
}

// Function to check if the password length is valid
int isLengthValid(const char *password) {
    int length = strlen(password);
    return (length >= MIN_LENGTH && length <= MAX_LENGTH);
}

// Function to check if the password contains at least one uppercase letter
int hasUppercase(const char *password) {
    while (*password) {
        if (isupper((unsigned char)*password)) {
            return 1; // True
        }
        password++;
    }
    return 0; // False
}

// Function to check if the password contains at least one lowercase letter
int hasLowercase(const char *password) {
    while (*password) {
        if (islower((unsigned char)*password)) {
            return 1; // True
        }
        password++;
    }
    return 0; // False
}

// Function to check if the password contains at least one digit
int hasDigit(const char *password) {
    while (*password) {
        if (isdigit((unsigned char)*password)) {
            return 1; // True
        }
        password++;
    }
    return 0; // False
}

// Function to check if the password contains at least one special character
int hasSpecialChar(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/`~";
    while (*password) {
        if (strchr(specialChars, *password)) {
            return 1; // True
        }
        password++;
    }
    return 0; // False
}

// Function to determine if the password is strong
int isPasswordStrong(const char *password) {
    if (!isLengthValid(password)) {
        return 0; // Not strong
    }
    if (!hasUppercase(password)) {
        return 0; // Not strong
    }
    if (!hasLowercase(password)) {
        return 0; // Not strong
    }
    if (!hasDigit(password)) {
        return 0; // Not strong
    }
    if (!hasSpecialChar(password)) {
        return 0; // Not strong
    }
    return 1; // Strong password
}

// Function to print the strength of the password
void printPasswordStrength(const char *password) {
    if (isPasswordStrong(password)) {
        printf("Your password is strong!\n");
    } else {
        printf("Your password is weak. Please make sure it:\n");
        printf("- Is between %d and %d characters long\n", MIN_LENGTH, MAX_LENGTH);
        printf("- Contains at least one uppercase letter\n");
        printf("- Contains at least one lowercase letter\n");
        printf("- Contains at least one digit\n");
        printf("- Contains at least one special character\n");
    }
}