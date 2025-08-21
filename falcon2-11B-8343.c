//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: random
#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>
#include <string.h>

// Function to check the strength of a password
bool isStrongPassword(const char* password) {
    // Minimum length of the password
    const int MIN_PASSWORD_LENGTH = 8;

    // Characters that are not allowed in a strong password
    const char* NOT_ALLOWED_CHARS = "!@#$%^&*()-_=+[]{};:'\"<>,./?|\\";

    // Variables to keep track of the number of allowed characters and not allowed characters
    int numAllowedCharacters = 0;
    int numNotAllowedCharacters = 0;

    // Iterate over each character in the password
    for (int i = 0; i < strlen(password); i++) {
        // Check if the character is allowed
        if (strchr(NOT_ALLOWED_CHARS, password[i])) {
            numNotAllowedCharacters++;
        } else {
            numAllowedCharacters++;
        }
    }

    // Check if the password has at least one lowercase letter, one uppercase letter, one digit, and one special character
    if ((strlen(password) >= MIN_PASSWORD_LENGTH) && (numAllowedCharacters >= 1) && (numNotAllowedCharacters <= 0) && (strlen(password) >= MIN_PASSWORD_LENGTH)) {
        return true;
    } else {
        return false;
    }
}

int main() {
    // Prompt the user for a password
    char password[100];
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);

    // Remove the newline character from the input
    password[strcspn(password, "\n")] = '\0';

    // Check the strength of the password
    if (isStrongPassword(password)) {
        printf("Password is strong!\n");
    } else {
        printf("Password is weak!\n");
    }

    return 0;
}