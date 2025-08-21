//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

typedef enum {WEAK, MEDIUM, STRONG} PasswordStrength;

// Function to check the strength of the password
PasswordStrength checkPasswordStrength(const char* password) {
    int length = strlen(password);
    
    // Check length
    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        return WEAK;
    }

    // Flags for character types
    int hasLower = 0, hasUpper = 0, hasDigit = 0, hasSpecial = 0;
    char* specialCharacters = "!@#$%^&*()-_=+[]{}|;:,.<>?/";

    for (int i = 0; i < length; i++) {
        if (islower(password[i])) hasLower = 1;
        else if (isupper(password[i])) hasUpper = 1;
        else if (isdigit(password[i])) hasDigit = 1;
        else if (strchr(specialCharacters, password[i])) hasSpecial = 1;
    }

    // Determine Strength
    if (hasLower && hasUpper && hasDigit && hasSpecial) {
        return STRONG;
    } else if ((hasLower && hasUpper && hasDigit) || (hasLower && hasUpper && hasSpecial)) {
        return MEDIUM;
    } else {
        return WEAK;
    }
}

// Function to get user input for password
void getPasswordInput(char* password, int maxLength) {
    printf("Enter your password: ");
    fgets(password, maxLength, stdin);
    
    // Remove newline character
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }
}

// Function to display the strength of the password
void displayStrength(PasswordStrength strength) {
    switch (strength) {
        case WEAK:
            printf("Password strength: WEAK\n");
            break;
        case MEDIUM:
            printf("Password strength: MEDIUM\n");
            break;
        case STRONG:
            printf("Password strength: STRONG\n");
            break;
    }
}

// Function to provide tips for creating a strong password
void givePasswordTips() {
    printf("Tips for a strong password:\n");
    printf("1. Use at least 8 characters (up to 20).\n");
    printf("2. Include uppercase and lowercase letters.\n");
    printf("3. Use numbers and special characters.\n");
    printf("4. Avoid common words and patterns (e.g., '12345', 'password').\n");
}

int main() {
    char password[MAX_LENGTH + 1];

    // Get password input from the user
    getPasswordInput(password, sizeof(password));

    // Check password strength
    PasswordStrength strength = checkPasswordStrength(password);

    // Display strength and tips
    displayStrength(strength);
    givePasswordTips();

    return 0;
}