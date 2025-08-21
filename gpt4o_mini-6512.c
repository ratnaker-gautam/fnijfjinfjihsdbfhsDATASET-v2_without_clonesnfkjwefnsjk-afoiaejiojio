//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: distributed
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

// Function prototypes
bool hasUpperCase(const char *password);
bool hasLowerCase(const char *password);
bool hasDigit(const char *password);
bool hasSpecialChar(const char *password);
int calculateStrengthScore(const char *password);
void evaluatePasswordStrength(const char *password);

// Main function
int main() {
    char password[100];

    printf("Enter a password to check its strength: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0; // Remove newline character

    evaluatePasswordStrength(password);
    return 0;
}

// Function to check for uppercase letters
bool hasUpperCase(const char *password) {
    while (*password) {
        if (*password >= 'A' && *password <= 'Z') {
            return true;
        }
        password++;
    }
    return false;
}

// Function to check for lowercase letters
bool hasLowerCase(const char *password) {
    while (*password) {
        if (*password >= 'a' && *password <= 'z') {
            return true;
        }
        password++;
    }
    return false;
}

// Function to check for numeric digits
bool hasDigit(const char *password) {
    while (*password) {
        if (*password >= '0' && *password <= '9') {
            return true;
        }
        password++;
    }
    return false;
}

// Function to check for special characters
bool hasSpecialChar(const char *password) {
    const char *special_chars = "!@#$%^&*()-_+=<>?";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return true;
        }
        password++;
    }
    return false;
}

// Function to calculate the strength score
int calculateStrengthScore(const char *password) {
    int score = 0;

    if (strlen(password) >= 8) score++;
    if (hasUpperCase(password)) score++;
    if (hasLowerCase(password)) score++;
    if (hasDigit(password)) score++;
    if (hasSpecialChar(password)) score++;

    return score;
}

// Function to evaluate and display the strength of the password
void evaluatePasswordStrength(const char *password) {
    int score = calculateStrengthScore(password);

    printf("Password Strength: ");
    switch (score) {
        case 0:
        case 1:
            printf("Very Weak\n");
            break;
        case 2:
            printf("Weak\n");
            break;
        case 3:
            printf("Moderate\n");
            break;
        case 4:
            printf("Strong\n");
            break;
        case 5:
            printf("Very Strong\n");
            break;
        default:
            printf("Error in strength calculation.\n");
    }
}