//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function prototypes
int checkLength(const char *password);
int checkUppercase(const char *password);
int checkLowercase(const char *password);
int checkDigit(const char *password);
int checkSpecialChar(const char *password);
void evaluatePasswordStrength(const char *password);

int main() {
    char password[MAX_LENGTH + 1];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (8-20 characters): ");
    fgets(password, sizeof(password), stdin);

    // Remove trailing newline character if present
    password[strcspn(password, "\n")] = 0;

    evaluatePasswordStrength(password);

    return 0;
}

void evaluatePasswordStrength(const char *password) {
    int length = checkLength(password);
    int uppercase = checkUppercase(password);
    int lowercase = checkLowercase(password);
    int digit = checkDigit(password);
    int specialChar = checkSpecialChar(password);

    int strengthCriteria = length + uppercase + lowercase + digit + specialChar;

    printf("Password Strength Evaluation:\n");
    printf("=============================\n");
    printf("Length: %s\n", length ? "Valid" : "Invalid");
    printf("Uppercase Letter: %s\n", uppercase ? "Present" : "Absent");
    printf("Lowercase Letter: %s\n", lowercase ? "Present" : "Absent");
    printf("Digit: %s\n", digit ? "Present" : "Absent");
    printf("Special Character: %s\n", specialChar ? "Present" : "Absent");

    if (strengthCriteria == 5) {
        printf("Your password is STRONG!\n");
    } else if (strengthCriteria >= 3) {
        printf("Your password is MODERATE.\n");
    } else {
        printf("Your password is WEAK. Consider using a stronger password.\n");
    }
}

int checkLength(const char *password) {
    return strlen(password) >= MIN_LENGTH && strlen(password) <= MAX_LENGTH;
}

int checkUppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int checkLowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int checkDigit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int checkSpecialChar(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{}|;:,.<>?~";
    while (*password) {
        if (strchr(specialChars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}