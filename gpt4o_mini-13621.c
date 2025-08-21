//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: curious
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
int checkLength(const char *password);
int checkUppercase(const char *password);
int checkLowercase(const char *password);
int checkDigits(const char *password);
int checkSpecialCharacters(const char *password);
int checkPasswordStrength(const char *password);
void displayStrengthMessage(int strength);

int main() {
    char password[256];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter a password to evaluate its strength: ");
    fgets(password, sizeof(password), stdin);
  
    // Remove newline character from the end of the password if it exists
    password[strcspn(password, "\n")] = 0;

    int strength = checkPasswordStrength(password);
    displayStrengthMessage(strength);

    return 0;
}

int checkLength(const char *password) {
    return strlen(password) >= 8;  // Minimum length of 8
}

int checkUppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1;  // Found an uppercase letter
        }
        password++;
    }
    return 0;  // No uppercase letter found
}

int checkLowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1;  // Found a lowercase letter
        }
        password++;
    }
    return 0;  // No lowercase letter found
}

int checkDigits(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1;  // Found at least one digit
        }
        password++;
    }
    return 0;  // No digit found
}

int checkSpecialCharacters(const char *password) {
    const char *specialChars = "!@#$%^&*()-_+=<>?{}[]|~`";

    while (*password) {
        if (strchr(specialChars, *password)) {
            return 1;  // Found a special character
        }
        password++;
    }
    return 0;  // No special character found
}

int checkPasswordStrength(const char *password) {
    int score = 0;

    score += checkLength(password);
    score += checkUppercase(password);
    score += checkLowercase(password);
    score += checkDigits(password);
    score += checkSpecialCharacters(password);

    return score;  // Return the total strength score
}

void displayStrengthMessage(int strength) {
    switch (strength) {
        case 0:
        case 1:
            printf("Weak Password: Your password must be longer and include a mix of characters.\n");
            break;
        case 2:
        case 3:
            printf("Moderate Password: Your password is decent, but could be improved.\n");
            break;
        case 4:
            printf("Strong Password: Great job! Your password is strong.\n");
            break;
        case 5:
            printf("Very Strong Password: Excellent! Your password meets all strength criteria.\n");
            break;
        default:
            printf("Unexpected strength score. Please double-check your input!\n");
            break;
    }
}