//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: surprised
/*
 * C Password Strength Checker Example Program
 *
 * This program checks the strength of a password and prints a message
 * indicating whether it's strong or weak.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to check the strength of a password
int check_password_strength(char *password) {
    int length = strlen(password);
    int score = 0;

    // Check for length
    if (length > 8) {
        score++;
    }

    // Check for uppercase letters
    int uppercase = 0;
    for (int i = 0; i < length; i++) {
        if (password[i] >= 'A' && password[i] <= 'Z') {
            uppercase++;
        }
    }
    if (uppercase > 0) {
        score++;
    }

    // Check for numbers
    int numbers = 0;
    for (int i = 0; i < length; i++) {
        if (password[i] >= '0' && password[i] <= '9') {
            numbers++;
        }
    }
    if (numbers > 0) {
        score++;
    }

    // Check for symbols
    int symbols = 0;
    for (int i = 0; i < length; i++) {
        if ((password[i] >= '!' && password[i] <= '/') ||
            (password[i] >= ':' && password[i] <= '@') ||
            (password[i] >= '[' && password[i] <= '`') ||
            (password[i] >= '{' && password[i] <= '~')) {
            symbols++;
        }
    }
    if (symbols > 0) {
        score++;
    }

    // Print message
    if (score >= 3) {
        printf("Strong password!\n");
    } else {
        printf("Weak password!\n");
    }

    return 0;
}

int main() {
    char password[100];
    printf("Enter your password: ");
    fgets(password, 100, stdin);
    check_password_strength(password);
    return 0;
}