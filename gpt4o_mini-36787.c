//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define min_length 8
#define max_length 20

int hasUpperCase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1; // Found an uppercase letter
        }
        password++;
    }
    return 0; // No uppercase letter found
}

int hasLowerCase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1; // Found a lowercase letter
        }
        password++;
    }
    return 0; // No lowercase letter found
}

int hasDigit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1; // Found a digit
        }
        password++;
    }
    return 0; // No digits found
}

int hasSpecialChar(const char *password) {
    const char *specialChars = "!@#$%^&*()-_+=<>?";
    while (*password) {
        if (strchr(specialChars, *password)) {
            return 1; // Found a special character
        }
        password++;
    }
    return 0; // No special characters found
}

int isValidLength(const char *password) {
    int len = strlen(password);
    return (len >= min_length && len <= max_length);
}

void checkPasswordStrength(const char *password) {
    if (!isValidLength(password)) {
        printf("Password must be between %d and %d characters.\n", min_length, max_length);
        return;
    }

    int upper = hasUpperCase(password);
    int lower = hasLowerCase(password);
    int digit = hasDigit(password);
    int special = hasSpecialChar(password);

    printf("Analyzing your password...\n");
    
    if (upper && lower && digit && special) {
        printf("Your password is Strong!\n");
    } else if ((upper && lower && digit) || (lower && digit && special)) {
        printf("Your password is Moderate.\n");
    } else {
        printf("Your password is Weak. Consider making it stronger.\n");
    }

    if (!upper) {
        printf("- Include at least one uppercase letter.\n");
    }
    if (!lower) {
        printf("- Include at least one lowercase letter.\n");
    }
    if (!digit) {
        printf("- Include at least one digit.\n");
    }
    if (!special) {
        printf("- Include at least one special character.\n");
    }
}

int main() {
    char password[100];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter a password to analyze: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove the newline character if it exists
    password[strcspn(password, "\n")] = 0;

    checkPasswordStrength(password);

    return 0;
}