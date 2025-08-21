//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
int checkLength(const char *password);
int checkUppercase(const char *password);
int checkLowercase(const char *password);
int checkDigit(const char *password);
int checkSpecialCharacter(const char *password);
const char* determineStrength(int score);

// Main function
int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter a password to check its strength (max %d characters): ", MAX_PASSWORD_LENGTH - 1);
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character if present
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }

    int score = 0;

    // Check each criterion and update the score
    if (checkLength(password)) score++;
    if (checkUppercase(password)) score++;
    if (checkLowercase(password)) score++;
    if (checkDigit(password)) score++;
    if (checkSpecialCharacter(password)) score++;

    // Determine the strength of the password based on the score
    const char *strength = determineStrength(score);

    printf("Your password strength is: %s\n", strength);

    return 0;
}

// Function to check the length of the password
int checkLength(const char *password) {
    return strlen(password) >= 8; // Minimum 8 characters
}

// Function to check if password contains uppercase letters
int checkUppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1; // Found an uppercase letter
        }
        password++;
    }
    return 0; // No uppercase letters found
}

// Function to check if password contains lowercase letters
int checkLowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1; // Found a lowercase letter
        }
        password++;
    }
    return 0; // No lowercase letters found
}

// Function to check if password contains digits
int checkDigit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1; // Found a digit
        }
        password++;
    }
    return 0; // No digits found
}

// Function to check if password contains special characters
int checkSpecialCharacter(const char *password) {
    const char *specialCharacters = "!@#$%^&*()-_=+[]{}|;:',.<>?/`~";
    while (*password) {
        if (strchr(specialCharacters, *password)) {
            return 1; // Found a special character
        }
        password++;
    }
    return 0; // No special characters found
}

// Function to determine the strength of the password based on score
const char* determineStrength(int score) {
    switch (score) {
        case 5:
            return "Very Strong";
        case 4:
            return "Strong";
        case 3:
            return "Moderate";
        case 2:
            return "Weak";
        case 1:
        case 0:
        default:
            return "Very Weak";
    }
}