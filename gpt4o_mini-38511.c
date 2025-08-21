//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: all-encompassing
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
const char* evaluatePasswordStrength(const char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    // Remove newline character if present
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }

    const char *strength = evaluatePasswordStrength(password);
    printf("Your password strength is: %s\n", strength);

    return 0;
}

int checkLength(const char *password) {
    return strlen(password) >= 8; // Minimum length is 8
}

int checkUppercase(const char *password) {
    while (*password) {
        if (isupper((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int checkLowercase(const char *password) {
    while (*password) {
        if (islower((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int checkDigit(const char *password) {
    while (*password) {
        if (isdigit((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int checkSpecialChar(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/`~";
    while (*password) {
        if (strchr(specialChars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

const char* evaluatePasswordStrength(const char *password) {
    int length = checkLength(password);
    int upper = checkUppercase(password);
    int lower = checkLowercase(password);
    int digit = checkDigit(password);
    int special = checkSpecialChar(password);

    int criteriaMet = length + upper + lower + digit + special;

    switch(criteriaMet) {
        case 5: return "Very Strong";
        case 4: return "Strong";
        case 3: return "Moderate";
        case 2: return "Weak";
        case 1: return "Very Weak";
        default: return "Invalid Password - must meet at least one criteria.";
    }
}