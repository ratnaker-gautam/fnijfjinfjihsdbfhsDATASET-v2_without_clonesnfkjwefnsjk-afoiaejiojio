//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

typedef enum {
    WEAK,
    MEDIUM,
    STRONG
} PasswordStrength;

PasswordStrength evaluatePasswordStrength(const char *password) {
    int length = strlen(password);
    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        return WEAK;
    }

    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;
    for (int i = 0; i < length; ++i) {
        if (isupper(password[i])) {
            hasUpper = 1;
        } else if (islower(password[i])) {
            hasLower = 1;
        } else if (isdigit(password[i])) {
            hasDigit = 1;
        } else if (ispunct(password[i])) {
            hasSpecial = 1;
        }
    }

    if (hasUpper && hasLower && hasDigit && hasSpecial) {
        return STRONG;
    } else if ((hasUpper && hasLower) || (hasUpper && hasDigit) || (hasLower && hasDigit)) {
        return MEDIUM;
    } else {
        return WEAK;
    }
}

void printStrength(PasswordStrength strength) {
    switch (strength) {
        case WEAK:
            printf("Password strength: WEAK\n");
            break;
        case MEDIUM:
            printf("Password strength: MEDIUM\n");
            break;
        case STRONG:
            printf("Password strength: STRONG\n");
            break;
        default:
            printf("An error occurred while evaluating password strength.\n");
            break;
    }
}

int main() {
    char password[100];
    
    printf("Enter your password (8 to 20 characters): ");
    fgets(password, sizeof(password), stdin);
    
    // Remove trailing newline
    password[strcspn(password, "\n")] = 0;

    PasswordStrength strength = evaluatePasswordStrength(password);
    printStrength(strength);

    return 0;
}