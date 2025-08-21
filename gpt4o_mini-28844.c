//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Alan Turing
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
int checkLength(const char *password);
int checkUppercase(const char *password);
int checkLowercase(const char *password);
int checkDigits(const char *password);
int checkSpecialCharacters(const char *password);
void evaluatePasswordStrength(const char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter a password to check its strength: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    
    // Remove newline character from the end
    password[strcspn(password, "\n")] = '\0';

    evaluatePasswordStrength(password);
    
    return 0;
}

// Check the length of the password
int checkLength(const char *password) {
    return strlen(password) >= 8; // Minimum length of 8 characters
}

// Check for at least one uppercase letter
int checkUppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Check for at least one lowercase letter
int checkLowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Check for at least one digit
int checkDigits(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Check for at least one special character
int checkSpecialCharacters(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{};:,.<>?/";
    while (*password) {
        if (strchr(specialChars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Evaluate the password strength
void evaluatePasswordStrength(const char *password) {
    int isLongEnough = checkLength(password);
    int hasUppercase = checkUppercase(password);
    int hasLowercase = checkLowercase(password);
    int hasDigit = checkDigits(password);
    int hasSpecialChar = checkSpecialCharacters(password);

    printf("Evaluating password strength...\n");
    
    // Count the number of criteria met
    int criteriaMet = isLongEnough + hasUppercase + hasLowercase + hasDigit + hasSpecialChar;

    // Provide feedback based on the criteria met
    if (criteriaMet == 5) {
        printf("Password Strength: Very Strong\n");
    } else if (criteriaMet == 4) {
        printf("Password Strength: Strong\n");
    } else if (criteriaMet == 3) {
        printf("Password Strength: Moderate\n");
    } else if (criteriaMet == 2) {
        printf("Password Strength: Weak\n");
    } else {
        printf("Password Strength: Very Weak\n");
    }

    // Output specific feedback to improve password
    printf("Criteria met:\n");
    printf("Length (8 or more): %s\n", isLongEnough ? "Yes" : "No");
    printf("Uppercase letter: %s\n", hasUppercase ? "Yes" : "No");
    printf("Lowercase letter: %s\n", hasLowercase ? "Yes" : "No");
    printf("Digit: %s\n", hasDigit ? "Yes" : "No");
    printf("Special character: %s\n", hasSpecialChar ? "Yes" : "No");
    
    if (criteriaMet < 2) {
        printf("Consider using a mix of letters, numbers, and special characters for a stronger password.\n");
    }
}