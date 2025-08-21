//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function prototypes
int hasLowercase(const char *password);
int hasUppercase(const char *password);
int hasDigit(const char *password);
int hasSpecialChar(const char *password);
void evaluatePasswordStrength(const char *password);

int main() {
    char password[MAX_LENGTH + 1]; // Buffer to hold the password

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (between %d and %d characters):\n", MIN_LENGTH, MAX_LENGTH);
    
    while (1) {
        fgets(password, sizeof(password), stdin); // Read a line of input
        password[strcspn(password, "\n")] = '\0'; // Remove the newline character

        if (strlen(password) < MIN_LENGTH || strlen(password) > MAX_LENGTH) {
            printf("Error: Password must be between %d and %d characters.\n", MIN_LENGTH, MAX_LENGTH);
            printf("Please try again:\n");
            continue;
        }

        // Evaluate the password strength
        evaluatePasswordStrength(password);
        break; // Exit the loop once valid input is processed
    }

    return 0;
}

// Function to check if the password contains at least one lowercase letter
int hasLowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1; // Lowercase letter found
        }
        password++;
    }
    return 0; // No lowercase letter found
}

// Function to check if the password contains at least one uppercase letter
int hasUppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1; // Uppercase letter found
        }
        password++;
    }
    return 0; // No uppercase letter found
}

// Function to check if the password contains at least one digit
int hasDigit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1; // Digit found
        }
        password++;
    }
    return 0; // No digit found
}

// Function to check if the password contains at least one special character
int hasSpecialChar(const char *password) {
    const char *specialChars = "!@#$%^&*()_-+=<>?{}[]|~:;";
    while (*password) {
        if (strchr(specialChars, *password)) {
            return 1; // Special character found
        }
        password++;
    }
    return 0; // No special character found
}

// Function to evaluate password strength and provide feedback
void evaluatePasswordStrength(const char *password) {
    int strengthScore = 0;
    
    if (hasLowercase(password)) strengthScore++;
    if (hasUppercase(password)) strengthScore++;
    if (hasDigit(password)) strengthScore++;
    if (hasSpecialChar(password)) strengthScore++;
    
    printf("Password strength evaluation:\n");
    if (strengthScore == 1) {
        printf("Weak: Consider adding more character types.\n");
    } else if (strengthScore == 2) {
        printf("Moderate: A decent password, but can be improved.\n");
    } else if (strengthScore == 3) {
        printf("Strong: Good job! Your password is strong.\n");
    } else if (strengthScore == 4) {
        printf("Very Strong: Excellent! Your password is very secure.\n");
    } else {
        printf("Invalid password: No suitable character types found.\n");
    }
    
    printf("Thank you for using the Password Strength Checker!\n");
}