//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
int checkLength(const char* password);
int checkUpperCase(const char* password);
int checkLowerCase(const char* password);
int checkDigits(const char* password);
int checkSpecialCharacters(const char* password);
void evaluatePasswordStrength(const char* password);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to the Ultimate Password Strength Checker!\n");
    printf("Please enter your password (up to 99 characters): ");
    
    // Reading password input from user
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    
    // Remove newline character if it exists
    password[strcspn(password, "\n")] = 0;

    // Evaluate the strength of the entered password
    evaluatePasswordStrength(password);

    return 0;
}

// Function to check password length
int checkLength(const char* password) {
    return strlen(password) >= 8;
}

// Function to check for uppercase letters
int checkUpperCase(const char* password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isupper(password[i])) {
            return 1; // Found an uppercase letter
        }
    }
    return 0; // No uppercase letter found
}

// Function to check for lowercase letters
int checkLowerCase(const char* password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (islower(password[i])) {
            return 1; // Found a lowercase letter
        }
    }
    return 0; // No lowercase letter found
}

// Function to check for digits
int checkDigits(const char* password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isdigit(password[i])) {
            return 1; // Found a digit
        }
    }
    return 0; // No digit found
}

// Function to check for special characters
int checkSpecialCharacters(const char* password) {
    const char specialChars[] = "!@#$%^&*()-_=+[]{}|;:,.<>?/";
    for (int i = 0; password[i] != '\0'; i++) {
        if (strchr(specialChars, password[i])) {
            return 1; // Found a special character
        }
    }
    return 0; // No special characters found
}

// Function to evaluate password strength
void evaluatePasswordStrength(const char* password) {
    int lengthCriteria = checkLength(password);
    int upperCaseCriteria = checkUpperCase(password);
    int lowerCaseCriteria = checkLowerCase(password);
    int digitCriteria = checkDigits(password);
    int specialCharacterCriteria = checkSpecialCharacters(password);

    int strengthScore = lengthCriteria + upperCaseCriteria + lowerCaseCriteria + digitCriteria + specialCharacterCriteria;

    printf("\nAnalyzing your password...\n");

    if (strengthScore >= 4) {
        printf("🚀 Your password is Strong! 🚀\n");
    } else if (strengthScore == 3) {
        printf("👌 Your password is Moderately Strong! 👌\n");
    } else if (strengthScore == 2) {
        printf("😬 Your password is Weak. 😬\n");
    } else {
        printf("❌ Your password is Very Weak! ❌\n");
    }

    // Give feedback on missing criteria
    printf("\nPassword Strength Criteria Not Met:\n");
    if (!lengthCriteria) {
        printf("- Add at least 8 characters.\n");
    }
    if (!upperCaseCriteria) {
        printf("- Include at least one uppercase letter.\n");
    }
    if (!lowerCaseCriteria) {
        printf("- Include at least one lowercase letter.\n");
    }
    if (!digitCriteria) {
        printf("- Include at least one digit.\n");
    }
    if (!specialCharacterCriteria) {
        printf("- Include at least one special character.\n");
    }

    printf("\nKeep your passwords safe and secure! 🔒\n");
}