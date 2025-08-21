//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: thoughtful
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8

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

bool hasSpecialCharacter(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+{}[]|;:'\",.<>?/`~";
    while (*password) {
        if (strchr(specialChars, *password)) {
            return true;
        }
        password++;
    }
    return false;
}

bool isValidLength(const char *password) {
    return strlen(password) >= MIN_LENGTH;
}

void checkPasswordStrength(const char *password) {
    if (!isValidLength(password)) {
        printf("Password must be at least %d characters long.\n", MIN_LENGTH);
        return;
    }

    int strengthScore = 0;

    if (hasUppercase(password)) strengthScore++;
    if (hasLowercase(password)) strengthScore++;
    if (hasDigit(password)) strengthScore++;
    if (hasSpecialCharacter(password)) strengthScore++;

    switch (strengthScore) {
        case 0:
        case 1:
            printf("Password strength: Weak\n");
            break;
        case 2:
            printf("Password strength: Moderate\n");
            break;
        case 3:
            printf("Password strength: Strong\n");
            break;
        case 4:
            printf("Password strength: Very Strong\n");
            break;
        default:
            printf("Error in password strength calculation.\n");
    }
}

int main() {
    char password[100];

    printf("Enter a password to check its strength: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from the end of the string
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }
    
    checkPasswordStrength(password);
    
    return 0;
}