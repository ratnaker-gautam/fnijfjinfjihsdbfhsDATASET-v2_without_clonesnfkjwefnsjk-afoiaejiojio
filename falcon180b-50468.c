//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MIN_PASSWORD_LENGTH 8

// Function to calculate the strength of a given password
int password_strength(char *password) {
    int length = strlen(password);
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special_char = 0;

    // Check if password meets minimum length requirement
    if (length < MIN_PASSWORD_LENGTH) {
        return 0;
    }

    // Check if password contains at least one uppercase letter
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
            break;
        }
    }

    // Check if password contains at least one lowercase letter
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            has_lowercase = 1;
            break;
        }
    }

    // Check if password contains at least one number
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            has_number = 1;
            break;
        }
    }

    // Check if password contains at least one special character
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            has_special_char = 1;
            break;
        }
    }

    // Calculate password strength based on criteria met
    int strength = 0;
    if (has_uppercase) {
        strength++;
    }
    if (has_lowercase) {
        strength++;
    }
    if (has_number) {
        strength++;
    }
    if (has_special_char) {
        strength++;
    }

    return strength;
}

int main() {
    char password[100];

    // Prompt user to enter a password
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);

    // Remove newline character from password input
    password[strcspn(password, "\n")] = '\0';

    // Check password strength
    int strength = password_strength(password);

    // Output password strength
    switch (strength) {
        case 0:
            printf("Password is too weak.\n");
            break;
        case 1:
            printf("Password is weak.\n");
            break;
        case 2:
            printf("Password is moderate.\n");
            break;
        case 3:
            printf("Password is strong.\n");
            break;
        case 4:
            printf("Password is very strong.\n");
            break;
    }

    return 0;
}