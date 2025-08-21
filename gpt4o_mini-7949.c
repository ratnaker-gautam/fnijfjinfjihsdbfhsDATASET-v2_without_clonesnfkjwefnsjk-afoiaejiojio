//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8

// Function to check the strength of a password
int checkPasswordStrength(const char *password) {
    int length = strlen(password);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;
    
    if (length < MIN_LENGTH) {
        return 0; // Weak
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

    if (hasUpper && hasLower && hasDigit && hasSpecial) {
        return 3; // Strong
    } 
    if ((hasUpper || hasLower) && (hasDigit || hasSpecial)) {
        return 2; // Medium
    }
    
    return 1; // Weak
}

// Function to suggest a better password
void suggestPassword() {
    printf("Consider using a password with the following characteristics:\n");
    printf("1. At least 8 characters long\n");
    printf("2. A mix of upper and lower case letters\n");
    printf("3. At least one digit\n");
    printf("4. At least one special character (e.g., @, #, $, %, etc.)\n");
}

// Main function
int main() {
    char password[256];
    
    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove the newline character from the string
    password[strcspn(password, "\n")] = 0;

    int strength = checkPasswordStrength(password);

    switch (strength) {
        case 3:
            printf("Your password is Strong! 🌟\n");
            break;
        case 2:
            printf("Your password is Medium. Consider making it stronger.\n");
            suggestPassword();
            break;
        case 1:
            printf("Your password is Weak! 🚫\n");
            suggestPassword();
            break;
        case 0:
        default:
            printf("Your password is too short! Must be at least %d characters long.\n", MIN_LENGTH);
            suggestPassword();
            break;
    }
    
    return 0;
}