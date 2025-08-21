//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// A function to check the strength of the password
bool checkPasswordStrength(char* password) {
    // Check if the password is empty
    if (strlen(password) == 0) {
        return false;
    }

    // Check for lowercase letters
    bool hasLowercase = false;
    for (int i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            hasLowercase = true;
        }
    }
    if (!hasLowercase) {
        return false;
    }

    // Check for uppercase letters
    bool hasUppercase = false;
    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            hasUppercase = true;
        }
    }
    if (!hasUppercase) {
        return false;
    }

    // Check for digits
    bool hasDigits = false;
    for (int i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            hasDigits = true;
        }
    }
    if (!hasDigits) {
        return false;
    }

    // Check for special characters
    bool hasSpecialChar = false;
    for (int i = 0; i < strlen(password); i++) {
        if (isalnum(password[i])) {
            hasSpecialChar = true;
        }
    }
    if (!hasSpecialChar) {
        return false;
    }

    // Check for minimum length of the password
    if (strlen(password) < 8) {
        return false;
    }

    // All checks passed, the password is strong
    return true;
}

int main() {
    char password[50];
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';  // Remove newline character

    if (checkPasswordStrength(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}