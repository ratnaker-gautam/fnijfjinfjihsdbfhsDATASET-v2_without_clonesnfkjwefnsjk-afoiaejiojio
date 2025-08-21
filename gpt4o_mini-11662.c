//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

bool hasUppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return true;
        }
        password++;
    }
    return false;
}

bool hasLowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return true;
        }
        password++;
    }
    return false;
}

bool hasDigit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return true;
        }
        password++;
    }
    return false;
}

bool hasSpecialChar(const char *password) {
    const char *specialChars = "!@#$%^&*()-_+=<>?{}[]|~`";
    while (*password) {
        if (strchr(specialChars, *password)) {
            return true;
        }
        password++;
    }
    return false;
}

int evaluatePasswordStrength(const char *password) {
    size_t length = strlen(password);
    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        return 0; // Length criteria not met
    }

    bool upper = hasUppercase(password);
    bool lower = hasLowercase(password);
    bool digit = hasDigit(password);
    bool special = hasSpecialChar(password);

    int strength = 0;
    if (upper) strength++;
    if (lower) strength++;
    if (digit) strength++;
    if (special) strength++;

    return strength;
}

void printStrengthMessage(int strength) {
    switch (strength) {
        case 0:
            printf("Password is too weak. It must have at least 8 characters.\n");
            break;
        case 1:
            printf("Weak: Consider adding more variety such as uppercase letters, digits, or special characters.\n");
            break;
        case 2:
            printf("Moderate: This password is better but can be improved for stronger security.\n");
            break;
        case 3:
            printf("Strong: Good job! Your password is secure but try adding more characters for even better security.\n");
            break;
        case 4:
            printf("Very Strong: Excellent! Your password is very secure with a good mix of character types.\n");
            break;
        default:
            printf("Error evaluating password strength.\n");
            break;
    }
}

int main() {
    char password[100];

    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character if exists
    password[strcspn(password, "\n")] = '\0';

    int strength = evaluatePasswordStrength(password);

    printStrengthMessage(strength);
    
    return 0;
}