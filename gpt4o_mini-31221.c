//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: shape shifting
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function prototypes
int checkLength(const char *password);
int checkUppercase(const char *password);
int checkLowercase(const char *password);
int checkDigits(const char *password);
int checkSpecialCharacters(const char *password);
void evaluatePasswordStrength(const char *password);

// Main function to run the password strength checker
int main() {
    char password[100];

    printf("******** Welcome to the Password Strength Checker ********\n");
    
    // Prompt for user input
    printf("Enter a password (8-20 characters): ");
    scanf("%99s", password); // Limiting input to avoid buffer overflow

    // Evaluate the strength of the entered password
    evaluatePasswordStrength(password);

    return 0;
}

// Function to check the length of the password
int checkLength(const char *password) {
    int length = strlen(password);
    return (length >= MIN_LENGTH && length <= MAX_LENGTH);
}

// Function to check for uppercase letters
int checkUppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1; // Found an uppercase letter
        }
        password++;
    }
    return 0; // No uppercase letter found
}

// Function to check for lowercase letters
int checkLowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1; // Found a lowercase letter
        }
        password++;
    }
    return 0; // No lowercase letter found
}

// Function to check for digits
int checkDigits(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1; // Found a digit
        }
        password++;
    }
    return 0; // No digit found
}

// Function to check for special characters
int checkSpecialCharacters(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/";
    
    while (*password) {
        if (strchr(specialChars, *password)) {
            return 1; // Found a special character
        }
        password++;
    }
    return 0; // No special character found
}

// Function to evaluate the strength of the password
void evaluatePasswordStrength(const char *password) {
    int hasLength = checkLength(password);
    int hasUpper = checkUppercase(password);
    int hasLower = checkLowercase(password);
    int hasDigit = checkDigits(password);
    int hasSpecial = checkSpecialCharacters(password);
    
    int strengthScore = hasUpper + hasLower + hasDigit + hasSpecial;
    
    if (hasLength) {
        printf("Password is of valid length.\n");

        if (strengthScore == 5) {
            printf("Your password is STRONG! 💪\n");
        } else if (strengthScore == 4) {
            printf("Your password is MODERATE. 🔒\n");
        } else if (strengthScore >= 2) {
            printf("Your password is FAIR. ⚠️\n");
        } else {
            printf("Your password is WEAK. Please consider using more variety. ❌\n");
        }
    } else {
        printf("Your password must be between %d and %d characters. ⚠️\n", MIN_LENGTH, MAX_LENGTH);
    }
}