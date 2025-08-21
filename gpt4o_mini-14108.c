//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
int isStrongPassword(const char* password);
void getPasswordInput(char* password, int maxLength);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Password Strength Checker\n");
    printf("=========================\n");

    getPasswordInput(password, MAX_PASSWORD_LENGTH);

    if (isStrongPassword(password)) {
        printf("The password is strong.\n");
    } else {
        printf("The password is weak. Consider using a stronger password.\n");
    }

    return 0;
}

// Function to retrieve user input for the password
void getPasswordInput(char* password, int maxLength) {
    printf("Enter your password (max %d characters): ", maxLength - 1);
    fgets(password, maxLength, stdin);
    
    // Remove newline character if present
    password[strcspn(password, "\n")] = '\0';
}

// Function to check if the password is strong
int isStrongPassword(const char* password) {
    int length = strlen(password);
    int hasUppercase = 0, hasLowercase = 0, hasDigit = 0, hasSpecial = 0;

    // Check if length is at least 8 characters
    if (length < 8) {
        return 0; // Weak
    }

    // Check for character types
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUppercase = 1;
        } else if (islower(password[i])) {
            hasLowercase = 1;
        } else if (isdigit(password[i])) {
            hasDigit = 1;
        } else if (ispunct(password[i])) {
            hasSpecial = 1;
        }
    }

    // A strong password should have at least one uppercase, one lowercase,
    // one digit, one special character, and be at least 8 characters long
    return hasUppercase && hasLowercase && hasDigit && hasSpecial;
}