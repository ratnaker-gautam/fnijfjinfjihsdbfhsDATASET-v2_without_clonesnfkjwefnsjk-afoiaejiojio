//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Cryptic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

typedef enum {WEAK, MEDIUM, STRONG} PasswordStrength;

// Function to check password strength
PasswordStrength checkPasswordStrength(const char *password) {
    int length = strlen(password);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;

    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        return WEAK;
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUpper = 1;
        } else if (islower(password[i])) {
            hasLower = 1;
        } else if (isdigit(password[i])) {
            hasDigit = 1;
        } else if (isalnum(password[i]) == 0) {
            hasSpecial = 1;
        }
    }

    // Determine strength based on character types
    if (hasUpper && hasLower && hasDigit && hasSpecial) {
        return STRONG;
    } else if ((hasUpper && hasLower) || (hasUpper && hasDigit) || 
               (hasLower && hasDigit) || (hasSpecial && hasDigit)) {
        return MEDIUM;
    }

    return WEAK;
}

// Function to print password strength
void printPasswordStrength(PasswordStrength strength) {
    switch (strength) {
        case WEAK:
            printf("Password strength: WEAK\n");
            printf("Tip: Use at least %d characters including uppercase, lowercase, digits, and special symbols.\n", MIN_LENGTH);
            break;
        case MEDIUM:
            printf("Password strength: MEDIUM\n");
            printf("Tip: You may consider enhancing security by adding more variety to your password.\n");
            break;
        case STRONG:
            printf("Password strength: STRONG\n");
            printf("Congratulations! Your password is strong.\n");
            break;
    }
}

// Main function to run the Password Strength Checker
int main() {
    char password[100];

    printf("Enter a password for strength check (max %d characters): ", MAX_LENGTH);
    if (fgets(password, sizeof(password), stdin) != NULL) {
        password[strcspn(password, "\n")] = 0; // Remove newline character
        PasswordStrength strength = checkPasswordStrength(password);
        printPasswordStrength(strength);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}