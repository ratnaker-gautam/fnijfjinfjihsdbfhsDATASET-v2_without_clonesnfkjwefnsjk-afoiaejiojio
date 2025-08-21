//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function to check the strength of a password
int checkPasswordStrength(const char* password) {
    int length = strlen(password);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;
    const char* specialChars = "!@#$%^&*()-_=+[]{};:,.<>?/|";

    // Check each character in the password
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUpper = 1;
        } else if (islower(password[i])) {
            hasLower = 1;
        } else if (isdigit(password[i])) {
            hasDigit = 1;
        } else if (strchr(specialChars, password[i]) != NULL) {
            hasSpecial = 1;
        }
    }

    // Determine the strength of the password
    if (length >= 12 && hasUpper && hasLower && hasDigit && hasSpecial) {
        return 5; // Very Strong
    } else if (length >= 10 && hasUpper && hasLower && hasDigit) {
        return 4; // Strong
    } else if (length >= 8 && (hasUpper || hasLower) && hasDigit) {
        return 3; // Moderate
    } else if (length >= 6) {
        return 2; // Weak
    } else {
        return 1; // Very Weak
    }
}

// Function to print the strength level based on the rating
void printStrengthLevel(int strength) {
    switch (strength) {
        case 5:
            printf("Password Strength: Very Strong\n");
            break;
        case 4:
            printf("Password Strength: Strong\n");
            break;
        case 3:
            printf("Password Strength: Moderate\n");
            break;
        case 2:
            printf("Password Strength: Weak\n");
            break;
        default:
            printf("Password Strength: Very Weak\n");
            break;
    }
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    // Prompt the user for input
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character if present
    password[strcspn(password, "\n")] = 0;

    // Check the password strength
    int strength = checkPasswordStrength(password);
    
    // Print the strength level
    printStrengthLevel(strength);

    return 0;
}