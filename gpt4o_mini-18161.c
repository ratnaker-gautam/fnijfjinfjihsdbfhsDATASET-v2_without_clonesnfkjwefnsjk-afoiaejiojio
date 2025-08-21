//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define PASSWORD_MIN_LENGTH 8
#define PASSWORD_MAX_LENGTH 20
#define MAX_ATTEMPTS 5

// Function to check the password strength
bool isPasswordStrong(const char *password) {
    int length = strlen(password);
    
    // Check length
    if (length < PASSWORD_MIN_LENGTH || length > PASSWORD_MAX_LENGTH) {
        return false;
    }

    bool hasUpper = false, hasLower = false, hasDigit = false, hasSpecial = false;

    // Iterate through the password characters
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUpper = true;
        } else if (islower(password[i])) {
            hasLower = true;
        } else if (isdigit(password[i])) {
            hasDigit = true;
        } else if (strchr("!@#$%^&*()-_=+[]{}|;:'\",.<>?/", password[i]) != NULL) {
            hasSpecial = true;
        }
    }

    return hasUpper && hasLower && hasDigit && hasSpecial;
}

// Function to display the strength of the password
void displayPasswordStrength(const char *password) {
    if (isPasswordStrong(password)) {
        printf("The password \"%s\" is strong!\n", password);
    } else {
        printf("The password \"%s\" is weak. Please try again.\n", password);
    }
}

int main() {
    char password[PASSWORD_MAX_LENGTH + 1]; // +1 for the null terminator
    int attempts = 0;

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter a password (8-20 characters, with uppercase, lowercase, digit, and special character):\n");

    while (attempts < MAX_ATTEMPTS) {
        printf("Attempt %d: ", attempts + 1);
        fgets(password, sizeof(password), stdin);
        
        // Remove newline character
        password[strcspn(password, "\n")] = '\0';

        if (strcmp(password, "") == 0) {
            printf("Password cannot be empty. Try again.\n");
            continue;
        }

        displayPasswordStrength(password);
        
        if (isPasswordStrong(password)) {
            printf("Congratulations! You've created a strong password!\n");
            break;
        } else {
            attempts++;
            if (attempts == MAX_ATTEMPTS) {
                printf("Maximum attempts reached. Please consider using a password manager for better security.\n");
            }
        }
    }

    printf("Thank you for using the Password Strength Checker!\n");
    return 0;
}