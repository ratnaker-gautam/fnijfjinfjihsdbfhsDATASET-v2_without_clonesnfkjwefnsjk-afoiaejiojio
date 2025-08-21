//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
int checkLength(const char *password);
int checkUpper(const char *password);
int checkLower(const char *password);
int checkDigit(const char *password);
int checkSpecial(const char *password);
int evaluateStrength(int length, int upper, int lower, int digit, int special);
void displayStrength(int strength);

// Constants for the strength levels
#define WEAK 0
#define MEDIUM 1
#define STRONG 2
#define VERY_STRONG 3

// Main function to drive the password strength checker
int main() {
    char password[128];
    
    printf("Welcome to the Mind-Bending Password Strength Checker!\n");
    printf("Enter your password (up to 127 characters): ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from fgets
    password[strcspn(password, "\n")] = 0;

    // Check password characteristics
    int length = checkLength(password);
    int upper = checkUpper(password);
    int lower = checkLower(password);
    int digit = checkDigit(password);
    int special = checkSpecial(password);

    // Evaluate overall password strength
    int strength = evaluateStrength(length, upper, lower, digit, special);
    displayStrength(strength);

    return 0;
}

// Function to check the length of the password
int checkLength(const char *password) {
    return strlen(password) >= 8;
}

// Function to check for uppercase letters
int checkUpper(const char *password) {
    for (int i = 0; password[i]; i++) {
        if (isupper(password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check for lowercase letters
int checkLower(const char *password) {
    for (int i = 0; password[i]; i++) {
        if (islower(password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check for digits
int checkDigit(const char *password) {
    for (int i = 0; password[i]; i++) {
        if (isdigit(password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check for special characters
int checkSpecial(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{}|;:'\"<>,.?/";
    for (int i = 0; password[i]; i++) {
        if (strchr(specialChars, password[i])) {
            return 1;
        }
    }
    return 0;
}

// Evaluate overall strength based on criteria checked
int evaluateStrength(int length, int upper, int lower, int digit, int special) {
    int score = 0;
    if (length) score++;
    if (upper) score++;
    if (lower) score++;
    if (digit) score++;
    if (special) score++;

    if (score >= 4) return VERY_STRONG;
    if (score == 3) return STRONG;
    if (score == 2) return MEDIUM;
    return WEAK;
}

// Display password strength
void displayStrength(int strength) {
    switch (strength) {
        case WEAK:
            printf("Your password strength is: WEAK\n");
            printf("A weak password is easily guessable. Consider adding:\n");
            printf("- More than 8 characters\n");
            printf("- Upper and lower case letters\n");
            printf("- Digits and special characters\n");
            break;
        case MEDIUM:
            printf("Your password strength is: MEDIUM\n");
            printf("A medium password is somewhat secure. Consider enhancing:\n");
            printf("- Adding more special characters\n");
            printf("- Increasing length to 12 or more characters\n");
            break;
        case STRONG:
            printf("Your password strength is: STRONG\n");
            printf("A strong password is difficult to crack. Still, consider:\n");
            printf("- Regularly changing your password\n");
            printf("- Using a password manager\n");
            break;
        case VERY_STRONG:
            printf("Your password strength is: VERY STRONG!\n");
            printf("You've created an excellent password! Tips to maintain:\n");
            printf("- Enable two-factor authentication where available\n");
            printf("- Keep your password confidential\n");
            break;
        default:
            printf("Unexpected evaluation!\n");
    }
}