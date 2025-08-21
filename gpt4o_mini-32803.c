//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8

// Function to check the strength of a password
int checkPasswordStrength(const char *password) {
    int length = strlen(password);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;

    if (length < MIN_LENGTH) {
        return 0; // Weak: Password too short
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUpper = 1;
        } else if (islower(password[i])) {
            hasLower = 1;
        } else if (isdigit(password[i])) {
            hasDigit = 1;
        } else if (ispunct(password[i])) {
            hasSpecial = 1;
        }
    }

    // Strong if it contains at least one upper case, one lower case, one digit, and one special character
    if (hasUpper && hasLower && hasDigit && hasSpecial) {
        return 2; // Strong
    }

    // Medium if it contains at least three of the four criteria
    if ((hasUpper + hasLower + hasDigit + hasSpecial) >= 3) {
        return 1; // Medium
    }

    return 0; // Weak
}

// Function to display strength message
void displayStrengthMessage(int strength) {
    switch (strength) {
        case 2:
            printf("Your password is strong! Well done.\n");
            break;
        case 1:
            printf("Your password is medium. Consider making it stronger.\n");
            break;
        case 0:
        default:
            printf("Your password is weak. Please choose a stronger password.\n");
            break;
    }
}

int main() {
    char password[128]; // Array to hold the password

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter a password to evaluate its strength:\n");

    // Read the password from the user
    fgets(password, sizeof(password), stdin);
    // Remove newline character from the end of the input
    password[strcspn(password, "\n")] = '\0';

    // Check password strength
    int strength = checkPasswordStrength(password);
    // Display the result
    displayStrengthMessage(strength);

    return 0; // Peacefully exit the program
}