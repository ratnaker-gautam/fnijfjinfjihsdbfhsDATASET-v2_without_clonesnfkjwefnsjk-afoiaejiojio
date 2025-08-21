//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
int checkLength(const char *password);
int checkUppercase(const char *password);
int checkLowercase(const char *password);
int checkDigits(const char *password);
int checkSpecialChars(const char *password);
void evaluatePasswordStrength(const char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character if present
    password[strcspn(password, "\n")] = 0;

    evaluatePasswordStrength(password);

    return 0;
}

// Function to check password length
int checkLength(const char *password) {
    return strlen(password) >= 8;
}

// Function to check presence of uppercase letters
int checkUppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check presence of lowercase letters
int checkLowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check presence of digits
int checkDigits(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check presence of special characters
int checkSpecialChars(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{}|;:',<.>/?";
    while (*password) {
        if (strchr(specialChars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to evaluate password strength
void evaluatePasswordStrength(const char *password) {
    int isStrong = 1;

    if (!checkLength(password)) {
        printf("Password must be at least 8 characters long.\n");
        isStrong = 0;
    }
    if (!checkUppercase(password)) {
        printf("Password must contain at least one uppercase letter.\n");
        isStrong = 0;
    }
    if (!checkLowercase(password)) {
        printf("Password must contain at least one lowercase letter.\n");
        isStrong = 0;
    }
    if (!checkDigits(password)) {
        printf("Password must contain at least one digit.\n");
        isStrong = 0;
    }
    if (!checkSpecialChars(password)) {
        printf("Password must contain at least one special character.\n");
        isStrong = 0;
    }

    if (isStrong) {
        printf("Password is strong!\n");
    } else {
        printf("Password is weak. Please improve it.\n");
    }
}