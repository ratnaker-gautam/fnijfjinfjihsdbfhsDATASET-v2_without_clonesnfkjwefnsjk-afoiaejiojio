//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 256

// Function prototypes
void checkPasswordStrength(const char *password);
int hasUpperCase(const char *password);
int hasLowerCase(const char *password);
int hasDigit(const char *password);
int hasSpecialChar(const char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter a password (max %d characters): ", MAX_PASSWORD_LENGTH - 1);
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    
    // Remove newline character if present
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }

    checkPasswordStrength(password);
    
    return 0;
}

// Function to check the strength of the password
void checkPasswordStrength(const char *password) {
    int length = strlen(password);
    int upper = hasUpperCase(password);
    int lower = hasLowerCase(password);
    int digit = hasDigit(password);
    int special = hasSpecialChar(password);

    printf("\nEvaluating your password...\n");

    if (length < 8) {
        printf("Strength: Weak (Password must be at least 8 characters long)\n");
    } else if (length < 12) {
        printf("Strength: Moderate (Consider adding more characters)\n");
    } else {
        printf("Strength: Strong (Good length!)\n");
    }

    if (!upper) {
        printf("Tip: Add at least one uppercase letter to strengthen your password.\n");
    }

    if (!lower) {
        printf("Tip: Add at least one lowercase letter to strengthen your password.\n");
    }
    
    if (!digit) {
        printf("Tip: Add at least one digit to strengthen your password.\n");
    }

    if (!special) {
        printf("Tip: Consider adding special characters (e.g., @, #, $) to make it harder to guess.\n");
    }

    if (upper && lower && digit && special && length >= 12) {
        printf("Congratulations! Your password is very strong!\n");
    }
}

// Function to check for uppercase letters
int hasUpperCase(const char *password) {
    while (*password) {
        if (isupper((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check for lowercase letters
int hasLowerCase(const char *password) {
    while (*password) {
        if (islower((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check for digits
int hasDigit(const char *password) {
    while (*password) {
        if (isdigit((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check for special characters
int hasSpecialChar(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{}|;:',<.>/?";
    while (*password) {
        if (strchr(specialChars, (unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}