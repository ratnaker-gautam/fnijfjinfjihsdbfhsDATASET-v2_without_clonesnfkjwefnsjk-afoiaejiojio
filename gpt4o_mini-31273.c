//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: distributed
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

// Function prototypes
bool checkLength(const char *password);
bool checkUpperCase(const char *password);
bool checkLowerCase(const char *password);
bool checkDigits(const char *password);
bool checkSpecialChars(const char *password);
const char* evaluateStrength(const char *password);

int main() {
    char password[256];
    printf("Enter a password to check its strength: ");
    scanf("%255s", password);  // Read user input, limit size to prevent overflow

    const char* strength = evaluateStrength(password);
    printf("Password Strength: %s\n", strength);

    return 0;
}

// Function to check the length of the password
bool checkLength(const char *password) {
    return strlen(password) >= 8; // Minimum length of 8 characters
}

// Function to check for uppercase letters
bool checkUpperCase(const char *password) {
    while (*password) {
        if (isupper(*password)) return true;
        password++;
    }
    return false;
}

// Function to check for lowercase letters
bool checkLowerCase(const char *password) {
    while (*password) {
        if (islower(*password)) return true;
        password++;
    }
    return false;
}

// Function to check for digits
bool checkDigits(const char *password) {
    while (*password) {
        if (isdigit(*password)) return true;
        password++;
    }
    return false;
}

// Function to check for special characters
bool checkSpecialChars(const char *password) {
    const char specialChars[] = "!@#$%^&*()-_=+[]{};:'\",.<>?/|`~";
    while (*password) {
        if (strchr(specialChars, *password)) return true;
        password++;
    }
    return false;
}

// Function to evaluate overall password strength
const char* evaluateStrength(const char *password) {
    bool hasLength = checkLength(password);
    bool hasUpper = checkUpperCase(password);
    bool hasLower = checkLowerCase(password);
    bool hasDigit = checkDigits(password);
    bool hasSpecial = checkSpecialChars(password);

    if (hasLength && hasUpper && hasLower && hasDigit && hasSpecial) {
        return "Strong";
    } else if ((hasLength && hasUpper && hasLower) || (hasLength && hasDigit && hasSpecial)) {
        return "Moderate";
    } else {
        return "Weak";
    }
}