//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: careful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function to check if the password meets the strength criteria
int checkPasswordStrength(const char *password) {
    int length = strlen(password);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;

    // Password length check
    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        printf("Password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
        return 0;
    }

    // Check for character types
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

    // Check for at least one character of each type
    if (!hasUpper) {
        printf("Password must contain at least one uppercase letter.\n");
    }
    if (!hasLower) {
        printf("Password must contain at least one lowercase letter.\n");
    }
    if (!hasDigit) {
        printf("Password must contain at least one digit.\n");
    }
    if (!hasSpecial) {
        printf("Password must contain at least one special character.\n");
    }

    // Return 1 if all conditions are satisfied, otherwise return 0
    return hasUpper && hasLower && hasDigit && hasSpecial;
}

// Function to provide a summary of the password validation process
void validatePassword(const char *password) {
    printf("Validating password: \"%s\"\n", password);
    int result = checkPasswordStrength(password);
    if (result) {
        printf("Password is strong!\n");
    } else {
        printf("Password is weak. Please try again.\n");
    }
}

int main() {
    char password[100];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (length %d-%d):\n", MIN_LENGTH, MAX_LENGTH);

    // Get password input from the user
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from the end of the password if it exists
    password[strcspn(password, "\n")] = 0;

    // Validate the entered password
    validatePassword(password);

    printf("Thank you for using the Password Strength Checker!\n");
    
    return 0;
}