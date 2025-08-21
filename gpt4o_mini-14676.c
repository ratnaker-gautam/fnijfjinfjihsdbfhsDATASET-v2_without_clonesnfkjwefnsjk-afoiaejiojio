//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
int checkLength(const char *password);
int checkUppercase(const char *password);
int checkLowercase(const char *password);
int checkDigit(const char *password);
int checkSpecialChar(const char *password);
void printPasswordStrength(int score);

int main() {
    char password[MAX_PASSWORD_LENGTH];
    
    printf("Enter your password (max %d characters): ", MAX_PASSWORD_LENGTH - 1);
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    // Remove trailing newline character from fgets
    password[strcspn(password, "\n")] = 0;

    int lengthValid = checkLength(password);
    int upperValid = checkUppercase(password);
    int lowerValid = checkLowercase(password);
    int digitValid = checkDigit(password);
    int specialCharValid = checkSpecialChar(password);

    // Calculate password strength score
    int strengthScore = lengthValid + upperValid + lowerValid + digitValid + specialCharValid;

    // Print password strength
    printPasswordStrength(strengthScore);

    return 0;
}

// Function to check password length
int checkLength(const char *password) {
    if (strlen(password) >= 8) {
        return 1; // Length is valid
    }
    return 0; // Length is invalid
}

// Function to check for uppercase letters
int checkUppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1; // Uppercase letter found
        }
        password++;
    }
    return 0; // No uppercase letter found
}

// Function to check for lowercase letters
int checkLowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1; // Lowercase letter found
        }
        password++;
    }
    return 0; // No lowercase letter found
}

// Function to check for digits
int checkDigit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1; // Digit found
        }
        password++;
    }
    return 0; // No digit found
}

// Function to check for special characters
int checkSpecialChar(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/`~";
    while (*password) {
        if (strchr(specialChars, *password)) {
            return 1; // Special character found
        }
        password++;
    }
    return 0; // No special character found
}

// Function to print password strength based on score
void printPasswordStrength(int score) {
    switch (score) {
        case 0:
            printf("Password strength: Very Weak\n");
            break;
        case 1:
            printf("Password strength: Weak\n");
            break;
        case 2:
            printf("Password strength: Fair\n");
            break;
        case 3:
            printf("Password strength: Good\n");
            break;
        case 4:
            printf("Password strength: Strong\n");
            break;
        case 5:
            printf("Password strength: Very Strong\n");
            break;
        default:
            break;
    }
}