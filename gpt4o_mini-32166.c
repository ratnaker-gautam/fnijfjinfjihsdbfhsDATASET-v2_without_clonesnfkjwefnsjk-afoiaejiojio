//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: distributed
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
int isStrongPassword(const char *password);
int hasUppercase(const char *password);
int hasLowercase(const char *password);
int hasDigit(const char *password);
int hasSpecialCharacter(const char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int strength;

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter a password (max %d characters): ", MAX_PASSWORD_LENGTH - 1);
    
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character if present
    password[strcspn(password, "\n")] = 0;

    strength = isStrongPassword(password);
    
    if (strength == 1) {
        printf("Your password is strong!\n");
    } else if (strength == 0) {
        printf("Your password is moderate. Consider adding more characters or complexity.\n");
    } else {
        printf("Your password is weak! Please try a different one.\n");
    }

    return 0;
}

// Function to evaluate the strength of the password
int isStrongPassword(const char *password) {
    int length = strlen(password);
    
    // Check for minimum length
    if (length < 8) {
        return -1; // Weak
    }
    
    // Evaluate other criteria
    int upper = hasUppercase(password);
    int lower = hasLowercase(password);
    int digit = hasDigit(password);
    int special = hasSpecialCharacter(password);
    
    // Determine strength
    if (upper && lower && digit && special) {
        return 1; // Strong
    } else if (upper + lower + digit + special >= 3) {
        return 0; // Moderate
    }

    return -1; // Weak
}

// Function to check for uppercase letters
int hasUppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check for lowercase letters
int hasLowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check for digits
int hasDigit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check for special characters
int hasSpecialCharacter(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/`~";
    
    while (*password) {
        if (strchr(specialChars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}