//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
int evaluatePasswordStrength(const char *password);
void printStrengthMessage(int strength);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Password Strength Checker\n");
    printf("==========================\n");
    printf("Enter a password (max %d characters): ", MAX_PASSWORD_LENGTH - 1);
    
    // Read password securely
    if (fgets(password, sizeof(password), stdin) != NULL) {
        // Remove the newline character
        password[strcspn(password, "\n")] = 0;

        // Evaluate password strength
        int strength = evaluatePasswordStrength(password);
        printStrengthMessage(strength);
    } else {
        printf("Error reading password.\n");
    }

    return 0;
}

// Function to evaluate the strength of the password
int evaluatePasswordStrength(const char *password) {
    int length = strlen(password);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;

    if (length < 8) {
        return 0; // Too short
    }

    // Check each character for criteria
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

    // Calculate strength based on combinations of criteria
    return hasUpper + hasLower + hasDigit + hasSpecial;
}

// Function to print a message based on the evaluated strength
void printStrengthMessage(int strength) {
    switch (strength) {
        case 0:
            printf("Weak: Password must be at least 8 characters long.\n");
            break;
        case 1:
            printf("Very Weak: Please use a mix of uppercase, lowercase, digits and special characters.\n");
            break;
        case 2:
            printf("Weak: Password needs more variety.\n");
            break;
        case 3:
            printf("Good: Your password is decent but could be improved.\n");
            break;
        case 4:
            printf("Strong: Excellent password choice!\n");
            break;
        default:
            printf("Unexpected error. Password strength evaluation failed.\n");
            break;
    }
}