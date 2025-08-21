//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Alan Turing
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function prototypes
int checkLength(const char *password);
int checkUpperCase(const char *password);
int checkLowerCase(const char *password);
int checkDigit(const char *password);
int checkSpecialChar(const char *password);
void evaluatePasswordStrength(const char *password);

int main() {
    char password[MAX_LENGTH + 1];
    
    printf("Enter a password (8 to 20 characters): ");
    if (fgets(password, sizeof(password), stdin) != NULL) {
        password[strcspn(password, "\n")] = 0; // Remove newline character
        evaluatePasswordStrength(password);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}

int checkLength(const char *password) {
    return (strlen(password) >= MIN_LENGTH && strlen(password) <= MAX_LENGTH);
}

int checkUpperCase(const char *password) {
    while (*password) {
        if (isupper((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int checkLowerCase(const char *password) {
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

void evaluatePasswordStrength(const char *password) {
    int strengthScore = 0;

    if (checkLength(password)) {
        strengthScore++;
    } else {
        printf("Password must be between %d and %d characters.\n", MIN_LENGTH, MAX_LENGTH);
    }

    if (checkUpperCase(password)) {
        strengthScore++;
    }
    
    if (checkLowerCase(password)) {
        strengthScore++;
    }
    
    if (checkDigit(password)) {
        strengthScore++;
    }
    
    if (checkSpecialChar(password)) {
        strengthScore++;
    }

    // Determine password strength
    switch (strengthScore) {
        case 1:
            printf("Password strength: Weak\n");
            break;
        case 2:
            printf("Password strength: Fair\n");
            break;
        case 3:
            printf("Password strength: Good\n");
            break;
        case 4:
            printf("Password strength: Strong\n");
            break;
        case 5:
            printf("Password strength: Very Strong\n");
            break;
        default:
            printf("Password strength: Very Weak\n");
    }
}