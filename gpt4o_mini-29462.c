//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8

// Function to check password strength
int checkPasswordStrength(const char *password) {
    int length = strlen(password);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;

    // Check the characters in the password
    for (int i = 0; i < length; i++) {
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

    // Storing results of checks
    int score = 0;
    if (length >= MIN_LENGTH) score++;
    if (hasUpper) score++;
    if (hasLower) score++;
    if (hasDigit) score++;
    if (hasSpecial) score++;

    return score;
}

// Function to provide feedback based on the score
void provideFeedback(int score) {
    switch (score) {
        case 0:
        case 1:
            printf("Your password is very weak.\n");
            printf("Consider adding a mix of uppercase letters, lowercase letters, numbers, and special characters.\n");
            break;
        case 2:
            printf("Your password is weak.\n");
            printf("Try to increase its length and complexity by adding more diverse characters.\n");
            break;
        case 3:
            printf("Your password is moderate.\n");
            printf("It may be okay, but could be stronger. Try to include a special character.\n");
            break;
        case 4:
            printf("Your password is strong!\n");
            printf("Keep up the good work and remember to change it regularly.\n");
            break;
        default:
            printf("Error: Unexpected score.\n");
    }
}

// Main function
int main() {
    char password[100];

    printf("Enter your password to check its strength: ");
    // Read input safely
    fgets(password, sizeof(password), stdin);
    // Remove newline character if present
    password[strcspn(password, "\n")] = '\0';

    // Determine password strength
    int strengthScore = checkPasswordStrength(password);
    
    // Provide feedback based on strength score
    provideFeedback(strengthScore);

    return 0;
}