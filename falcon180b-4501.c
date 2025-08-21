//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: excited
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length = 0;
    int has_upper = 0;
    int has_lower = 0;
    int has_number = 0;
    int has_special = 0;

    printf("Welcome to the Password Strength Checker!\n");
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    // Remove newline character from password
    password[strcspn(password, "\n")] = '\0';

    length = strlen(password);

    // Check for uppercase letters
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_upper = 1;
            break;
        }
    }

    // Check for lowercase letters
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            has_lower = 1;
            break;
        }
    }

    // Check for numbers
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            has_number = 1;
            break;
        }
    }

    // Check for special characters
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            has_special = 1;
            break;
        }
    }

    // Determine password strength
    int strength = 0;
    if (length >= 8) {
        strength++;
    }
    if (has_upper && has_lower) {
        strength++;
    }
    if (has_number) {
        strength++;
    }
    if (has_special) {
        strength++;
    }

    // Print password strength
    printf("\nPassword Strength: ");
    if (strength == 0) {
        printf("Very Weak\n");
    } else if (strength == 1) {
        printf("Weak\n");
    } else if (strength == 2) {
        printf("Moderate\n");
    } else if (strength == 3) {
        printf("Strong\n");
    } else {
        printf("Very Strong\n");
    }

    return 0;
}