//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: calm
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check password strength
int checkPasswordStrength(char *password) {
    // Define minimum length of password
    int minLength = 8;

    // Define characters allowed in password
    char *allowedChars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()";

    // Define number of characters in allowedChars
    int allowedCharsLength = strlen(allowedChars);

    // Check password length
    if (strlen(password) < minLength) {
        return 0;
    }

    // Check if password contains any allowed characters
    int containsAllowedChar = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (password[i] >= 'a' && password[i] <= 'z' || password[i] >= 'A' && password[i] <= 'Z' || password[i] >= '0' && password[i] <= '9') {
            containsAllowedChar = 1;
            break;
        }
    }

    // Check if password contains special characters
    int containsSpecialChar = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (password[i] == '!') {
            containsSpecialChar = 1;
            break;
        }
        if (password[i] == '@') {
            containsSpecialChar = 1;
            break;
        }
        if (password[i] == '#') {
            containsSpecialChar = 1;
            break;
        }
        if (password[i] == '$') {
            containsSpecialChar = 1;
            break;
        }
        if (password[i] == '%') {
            containsSpecialChar = 1;
            break;
        }
        if (password[i] == '^') {
            containsSpecialChar = 1;
            break;
        }
        if (password[i] == '&') {
            containsSpecialChar = 1;
            break;
        }
        if (password[i] == '*') {
            containsSpecialChar = 1;
            break;
        }
        if (password[i] == '(') {
            containsSpecialChar = 1;
            break;
        }
        if (password[i] == ')') {
            containsSpecialChar = 1;
            break;
        }
    }

    // Check if password contains digits
    int containsDigit = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (password[i] >= '0' && password[i] <= '9') {
            containsDigit = 1;
            break;
        }
    }

    // Check if password contains upper and lower case characters
    int containsUpperCase = 0;
    int containsLowerCase = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (password[i] >= 'A' && password[i] <= 'Z') {
            containsUpperCase = 1;
            break;
        }
        if (password[i] >= 'a' && password[i] <= 'z') {
            containsLowerCase = 1;
            break;
        }
    }

    // Check if password contains both upper and lower case characters
    if (containsUpperCase && containsLowerCase) {
        return 1;
    }

    // Return strength based on checks
    if (containsAllowedChar && containsSpecialChar && containsDigit && containsUpperCase && containsLowerCase) {
        return 3;
    } else if (containsAllowedChar && containsSpecialChar && containsDigit && containsUpperCase) {
        return 2;
    } else if (containsAllowedChar && containsSpecialChar && containsDigit && containsLowerCase) {
        return 1;
    } else if (containsAllowedChar && containsSpecialChar && containsDigit) {
        return 0;
    } else if (containsAllowedChar && containsSpecialChar) {
        return -1;
    } else if (containsAllowedChar) {
        return -2;
    } else if (containsSpecialChar) {
        return -3;
    } else if (containsDigit) {
        return -4;
    } else if (containsUpperCase) {
        return -5;
    } else if (containsLowerCase) {
        return -6;
    } else {
        return -7;
    }
}

int main() {
    char password[100];

    printf("Enter password: ");
    fgets(password, 100, stdin);

    // Remove newline character
    password[strcspn(password, "\n")] = '\0';

    int strength = checkPasswordStrength(password);

    if (strength == 1) {
        printf("Password strength: Weak\n");
    } else if (strength == 2) {
        printf("Password strength: Moderate\n");
    } else if (strength == 3) {
        printf("Password strength: Strong\n");
    } else {
        printf("Invalid password\n");
    }

    return 0;
}