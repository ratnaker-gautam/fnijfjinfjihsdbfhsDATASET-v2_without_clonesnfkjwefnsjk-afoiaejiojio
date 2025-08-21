//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
int isStrongPassword(const char *password);
void displayStrength(int score);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (max %d characters): ", MAX_PASSWORD_LENGTH - 1);
    
    // Getting user input
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    // Remove newline character from password if present
    password[strcspn(password, "\n")] = 0;

    // Evaluate the strength of the password
    int strengthScore = isStrongPassword(password);
    
    // Display the result
    displayStrength(strengthScore);

    return 0;
}

// Function to evaluate the strength of the password
int isStrongPassword(const char *password) {
    int length = strlen(password);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;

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

    // Calculate the strength score
    int score = 0;
    if (length >= 8) score += 1;
    if (hasUpper) score += 1;
    if (hasLower) score += 1;
    if (hasDigit) score += 1;
    if (hasSpecial) score += 1;

    return score;
}

// Function to display the strength of the password based on the score
void displayStrength(int score) {
    printf("\nYour password strength score: %d\n", score);
    
    switch (score) {
        case 0:
        case 1:
            printf("Strength: Very Weak! Consider using a longer password with various character types.\n");
            break;
        case 2:
            printf("Strength: Weak. Mix in uppercase letters, numbers, and special characters for better security.\n");
            break;
        case 3:
            printf("Strength: Moderate. Good, but can be improved. Try making it even longer and more complex.\n");
            break;
        case 4:
            printf("Strength: Strong! Great job! Your password is complex and secure.\n");
            break;
        default:
            printf("Invalid score! Please check your password input.\n");
            break;
    }
}