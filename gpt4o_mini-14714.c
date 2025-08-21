//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
int checkPasswordStrength(const char *password);
void evaluatePasswordStrength(int strengthScore);

int main() {
    char password[128]; // Array to store the password input

    printf("Enter a password to check its strength: ");
    fgets(password, sizeof(password), stdin); // Read password input from user

    // Remove newline character if present
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }

    // Check the strength of the password
    int strengthScore = checkPasswordStrength(password);
    evaluatePasswordStrength(strengthScore);

    return 0;
}

// Function to check the strength of a password
int checkPasswordStrength(const char *password) {
    int lengthCriteria = 0, upperCaseCriteria = 0;
    int lowerCaseCriteria = 0, digitCriteria = 0, specialCharCriteria = 0;
    int score = 0;

    // Calculate criteria
    size_t length = strlen(password);
    if (length >= 8) {
        lengthCriteria = 1; // Length criterion met
    }
    
    // Check for different character types
    for (size_t i = 0; i < length; i++) {
        if (isupper(password[i])) {
            upperCaseCriteria = 1;
        } else if (islower(password[i])) {
            lowerCaseCriteria = 1;
        } else if (isdigit(password[i])) {
            digitCriteria = 1;
        } else if (ispunct(password[i]) || isspace(password[i])) {
            specialCharCriteria = 1;
        }
    }

    // Calculate the total score based on criteria
    score += lengthCriteria * 2;         // Length criteria => 2 points
    score += upperCaseCriteria * 1;      // Upper case criteria => 1 point
    score += lowerCaseCriteria * 1;      // Lower case criteria => 1 point
    score += digitCriteria * 1;           // Digit criteria => 1 point
    score += specialCharCriteria * 2;    // Special character criteria => 2 points

    return score; // Return final strength score
}

// Function to evaluate the password strength based on the score
void evaluatePasswordStrength(int strengthScore) {
    printf("Password Strength Score: %d\n", strengthScore);
    if (strengthScore < 3) {
        printf("Weak password. Try using a mix of upper case, lower case, numbers, and special characters.\n");
    } else if (strengthScore <= 5) {
        printf("Moderate password. Consider adding more complexity.\n");
    } else {
        printf("Strong password! Well done.\n");
    }
}