//GEMINI-pro DATASET v1.0 Category: Password Strength Checker ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to check if a character is a digit
int isDigit(char c) {
    return c >= '0' && c <= '9';
}

// Function to check if a character is a lowercase letter
int isLowercaseLetter(char c) {
    return c >= 'a' && c <= 'z';
}

// Function to check if a character is an uppercase letter
int isUppercaseLetter(char c) {
    return c >= 'A' && c <= 'Z';
}

// Function to check if a character is a special character
int isSpecialCharacter(char c) {
    return !isDigit(c) && !isLowercaseLetter(c) && !isUppercaseLetter(c);
}

// Function to check if a password is strong
int isStrongPassword(char *password, int length) {
    // Check if the password is long enough
    if (length < 8) {
        return 0;
    }

    // Check if the password contains at least one digit
    int hasDigit = 0;
    for (int i = 0; i < length; i++) {
        if (isDigit(password[i])) {
            hasDigit = 1;
            break;
        }
    }
    if (!hasDigit) {
        return 0;
    }

    // Check if the password contains at least one lowercase letter
    int hasLowercaseLetter = 0;
    for (int i = 0; i < length; i++) {
        if (isLowercaseLetter(password[i])) {
            hasLowercaseLetter = 1;
            break;
        }
    }
    if (!hasLowercaseLetter) {
        return 0;
    }

    // Check if the password contains at least one uppercase letter
    int hasUppercaseLetter = 0;
    for (int i = 0; i < length; i++) {
        if (isUppercaseLetter(password[i])) {
            hasUppercaseLetter = 1;
            break;
        }
    }
    if (!hasUppercaseLetter) {
        return 0;
    }

    // Check if the password contains at least one special character
    int hasSpecialCharacter = 0;
    for (int i = 0; i < length; i++) {
        if (isSpecialCharacter(password[i])) {
            hasSpecialCharacter = 1;
            break;
        }
    }
    if (!hasSpecialCharacter) {
        return 0;
    }

    // The password is strong
    return 1;
}

// Function to generate a random password
char *generateRandomPassword(int length) {
    // Create an array to store the password
    char *password = malloc(length + 1);

    // Generate a random password
    for (int i = 0; i < length; i++) {
        int randomCharacter = rand() % 94 + 33;
        password[i] = randomCharacter;
    }

    // Terminate the password with a null character
    password[length] = '\0';

    // Return the password
    return password;
}

// Function to test the password strength checker
void testPasswordStrengthChecker() {
    // Create a test password
    char *password = "Password123!";

    // Check if the password is strong
    int isStrong = isStrongPassword(password, strlen(password));

    // Print the result
    if (isStrong) {
        printf("The password is strong.\n");
    } else {
        printf("The password is not strong.\n");
    }
}

// Main function
int main() {
    // Test the password strength checker
    testPasswordStrengthChecker();

    return 0;
}