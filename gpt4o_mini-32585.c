//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function prototypes
int isLengthValid(char *password);
int hasUpperCase(char *password);
int hasLowerCase(char *password);
int hasDigit(char *password);
int hasSpecialChar(char *password);
void analyzePassword(char *password);

int main() {
    char password[MAX_LENGTH];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (max %d characters): ", MAX_LENGTH - 1);
    
    fgets(password, MAX_LENGTH, stdin);
    // Remove newline character from fgets
    password[strcspn(password, "\n")] = 0;

    analyzePassword(password);

    return 0;
}

// Function to check the length of the password
int isLengthValid(char *password) {
    return strlen(password) >= 8; // Minimum length requirement
}

// Function to check if password has upper case letters
int hasUpperCase(char *password) {
    for (int i = 0; password[i]; i++) {
        if (isupper(password[i])) return 1;
    }
    return 0;
}

// Function to check if password has lower case letters
int hasLowerCase(char *password) {
    for (int i = 0; password[i]; i++) {
        if (islower(password[i])) return 1;
    }
    return 0;
}

// Function to check if password has digits
int hasDigit(char *password) {
    for (int i = 0; password[i]; i++) {
        if (isdigit(password[i])) return 1;
    }
    return 0;
}

// Function to check if password has special characters
int hasSpecialChar(char *password) {
    const char *specialChars = "!@#$%^&*()-_+=<>?{}[]|~"; // Define special characters
    for (int i = 0; password[i]; i++) {
        if (strchr(specialChars, password[i]) != NULL) return 1;
    }
    return 0;
}

// Function to analyze the password and display strength
void analyzePassword(char *password) {
    int lengthValid = isLengthValid(password);
    int upperCaseValid = hasUpperCase(password);
    int lowerCaseValid = hasLowerCase(password);
    int digitValid = hasDigit(password);
    int specialCharValid = hasSpecialChar(password);
    
    printf("\nPassword Analysis:\n");
    printf("-------------------\n");
    
    if (lengthValid) {
        printf("✔ Length: Valid (8 or more characters)\n");
    } else {
        printf("✖ Length: Invalid (must be at least 8 characters)\n");
    }

    if (upperCaseValid) {
        printf("✔ Upper Case: Valid\n");
    } else {
        printf("✖ Upper Case: Invalid (must include at least one upper case letter)\n");
    }

    if (lowerCaseValid) {
        printf("✔ Lower Case: Valid\n");
    } else {
        printf("✖ Lower Case: Invalid (must include at least one lower case letter)\n");
    }

    if (digitValid) {
        printf("✔ Digit: Valid\n");
    } else {
        printf("✖ Digit: Invalid (must include at least one digit)\n");
    }

    if (specialCharValid) {
        printf("✔ Special Character: Valid\n");
    } else {
        printf("✖ Special Character: Invalid (must include at least one special character)\n");
    }

    // Summary of password strength
    int validCount = lengthValid + upperCaseValid + lowerCaseValid + digitValid + specialCharValid;
    if (validCount == 5) {
        printf("\n🔥 Strong Password! You are secure!\n");
    } else if (validCount >= 3) {
        printf("\n🔒 Moderate Password! Good, but could use some complexity.\n");
    } else {
        printf("\n⚠️ Weak Password! Consider strengthening it for better security.\n");
    }
}