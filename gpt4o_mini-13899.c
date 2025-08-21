//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function prototypes
int isLengthValid(const char *password);
int hasUpperCase(const char *password);
int hasLowerCase(const char *password);
int hasDigit(const char *password);
int hasSpecialCharacter(const char *password);
const char* getPasswordStrength(int score);

int main() {
    char password[MAX_LENGTH + 1];
    int score = 0;

    printf("Welcome to the Password Strength Checker! 🎉\n");
    printf("Please enter your password (8 to 20 characters): ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from fgets
    password[strcspn(password, "\n")] = 0;

    // Validate password length
    if (!isLengthValid(password)) {
        printf("Oops! Password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
        return 1;
    }

    // Check for different strength criteria
    if (hasUpperCase(password)) score++;
    if (hasLowerCase(password)) score++;
    if (hasDigit(password)) score++;
    if (hasSpecialCharacter(password)) score++;

    // Output the password strength level
    printf("Your password strength is: %s\n", getPasswordStrength(score));

    return 0;
}

// Function to check if password length is valid
int isLengthValid(const char *password) {
    int length = strlen(password);
    return length >= MIN_LENGTH && length <= MAX_LENGTH;
}

// Function to check if password has at least one uppercase letter
int hasUpperCase(const char *password) {
    while (*password) {
        if (isupper((unsigned char)*password)) {
            return 1; // Found an uppercase letter
        }
        password++;
    }
    return 0; // No uppercase letter found
}

// Function to check if password has at least one lowercase letter
int hasLowerCase(const char *password) {
    while (*password) {
        if (islower((unsigned char)*password)) {
            return 1; // Found a lowercase letter
        }
        password++;
    }
    return 0; // No lowercase letter found
}

// Function to check if password has at least one digit
int hasDigit(const char *password) {
    while (*password) {
        if (isdigit((unsigned char)*password)) {
            return 1; // Found a digit
        }
        password++;
    }
    return 0; // No digit found
}

// Function to check if password has at least one special character
int hasSpecialCharacter(const char *password) {
    const char *specialChars = "!@#$%^&*()-_=+[]{};:'\",.<>?/";
    while (*password) {
        if (strchr(specialChars, (unsigned char)*password)) {
            return 1; // Found a special character
        }
        password++;
    }
    return 0; // No special character found
}

// Function to return password strength message based on score
const char* getPasswordStrength(int score) {
    switch (score) {
        case 0: return "Very Weak 😞";
        case 1: return "Weak 😐";
        case 2: return "Moderate 🙂";
        case 3: return "Strong 😄";
        case 4: return "Very Strong 🚀";
        default: return "Unknown Strength";
    }
}