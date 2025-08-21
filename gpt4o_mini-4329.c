//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function Prototypes
int checkLength(const char *password);
int checkUppercase(const char *password);
int checkLowercase(const char *password);
int checkDigit(const char *password);
int checkSpecial(const char *password);
int checkCommon(const char *password);

// Main Function
int main() {
    char password[100];
    printf("Welcome to the Password Strength Checker!\n");
    
    while (1) {
        printf("Please enter a password to check its strength: ");
        scanf("%99s", password); // Safely read the password

        int length = checkLength(password);
        int uppercase = checkUppercase(password);
        int lowercase = checkLowercase(password);
        int digit = checkDigit(password);
        int special = checkSpecial(password);
        int common = checkCommon(password);

        // Determine password strength
        int score = length + uppercase + lowercase + digit + special - common;

        printf("Password Evaluation:\n");
        printf("   Length: %d (should be at least 8)\n", length);
        printf("   Uppercase letters: %d\n", uppercase);
        printf("   Lowercase letters: %d\n", lowercase);
        printf("   Digits: %d\n", digit);
        printf("   Special characters: %d\n", special);
        printf("   Common password penalty: %d\n", common);
        printf("   Total score: %d\n", score);
        
        // Strength Level
        if (score < 3) {
            printf("Password strength: Weak\n\n");
        } else if (score < 5) {
            printf("Password strength: Moderate\n\n");
        } else {
            printf("Password strength: Strong\n\n");
        }
        
        char choice;
        printf("Would you like to check another password? (y/n): ");
        scanf(" %c", &choice);
        if (choice != 'y' && choice != 'Y') {
            break;
        }
    }
    printf("Thank you for using the Password Strength Checker! Goodbye!\n");
    return 0;
}

// Function Implementations
int checkLength(const char *password) {
    return strlen(password) >= 8 ? 1 : 0;
}

int checkUppercase(const char *password) {
    int count = 0;
    while (*password) {
        if (isupper(*password++)) {
            count++;
        }
    }
    return count;
}

int checkLowercase(const char *password) {
    int count = 0;
    while (*password) {
        if (islower(*password++)) {
            count++;
        }
    }
    return count;
}

int checkDigit(const char *password) {
    int count = 0;
    while (*password) {
        if (isdigit(*password++)) {
            count++;
        }
    }
    return count;
}

int checkSpecial(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{};:'\",.<>/?";
    int count = 0;
    while (*password) {
        if (strchr(specialChars, *password++)) {
            count++;
        }
    }
    return count;
}

int checkCommon(const char *password) {
    const char *commonPasswords[] = {
        "123456", "password", "123456789", "12345678", "12345", 
        "1234567", "qwerty", "abc123", "letmein", "football"
    };
    int count = 0;
    for (int i = 0; i < 10; i++) {
        if (strcmp(password, commonPasswords[i]) == 0) {
            count++;
            break; // No need to continue if a match is found
        }
    }
    return count;
}