//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: decentralized
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function prototypes
bool hasUpperCase(const char *password);
bool hasLowerCase(const char *password);
bool hasDigit(const char *password);
bool hasSpecialChar(const char *password);
bool isValidLength(const char *password);
void evaluatePasswordStrength(const char *password);

int main() {
    char password[MAX_LENGTH + 1];
    
    printf("Enter your password (8-20 characters): ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character if exists
    password[strcspn(password, "\n")] = 0;

    evaluatePasswordStrength(password);
    
    return 0;
}

// Check if password has at least one uppercase letter
bool hasUpperCase(const char *password) {
    while (*password) {
        if (isupper(*password))
            return true;
        password++;
    }
    return false;
}

// Check if password has at least one lowercase letter
bool hasLowerCase(const char *password) {
    while (*password) {
        if (islower(*password))
            return true;
        password++;
    }
    return false;
}

// Check if password has at least one digit
bool hasDigit(const char *password) {
    while (*password) {
        if (isdigit(*password))
            return true;
        password++;
    }
    return false;
}

// Check if password has at least one special character
bool hasSpecialChar(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/";
    while (*password) {
        if (strchr(specialChars, *password))
            return true;
        password++;
    }
    return false;
}

// Check if password has a valid length
bool isValidLength(const char *password) {
    int length = strlen(password);
    return (length >= MIN_LENGTH && length <= MAX_LENGTH);
}

// Evaluate password strength based on various criteria
void evaluatePasswordStrength(const char *password) {
    if (!isValidLength(password)) {
        printf("Password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
        return;
    }

    bool upper = hasUpperCase(password);
    bool lower = hasLowerCase(password);
    bool digit = hasDigit(password);
    bool special = hasSpecialChar(password);
    
    int strengthScore = 0;
    
    if (upper) strengthScore++;
    if (lower) strengthScore++;
    if (digit) strengthScore++;
    if (special) strengthScore++;

    printf("Password Strength Evaluation:\n");
    printf("Contains upper case: %s\n", upper ? "Yes" : "No");
    printf("Contains lower case: %s\n", lower ? "Yes" : "No");
    printf("Contains digit: %s\n", digit ? "Yes" : "No");
    printf("Contains special character: %s\n", special ? "Yes" : "No");

    switch (strengthScore) {
        case 4:
            printf("Strength: Very Strong\n");
            break;
        case 3:
            printf("Strength: Strong\n");
            break;
        case 2:
            printf("Strength: Moderate\n");
            break;
        case 1:
            printf("Strength: Weak\n");
            break;
        default:
            printf("Strength: Very Weak\n");
            break;
    }
}