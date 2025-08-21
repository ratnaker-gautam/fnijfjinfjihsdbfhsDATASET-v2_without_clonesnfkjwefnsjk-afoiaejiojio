//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to calculate strength score of a password
int calculate_strength_score(const char *password) {
    int length = strlen(password);
    int score = 0;
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    // Define the set of special characters
    const char special_chars[] = "!@#$%^&*()-_=+[]{};:',.<>?/";

    // Iterate through the password and update character type flags
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_upper = 1;
        } else if (islower(password[i])) {
            has_lower = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else if (strchr(special_chars, password[i])) {
            has_special = 1;
        }
    }

    // Add score based on the presence of different character types
    score += length >= 8 ? 2 : 0;   // Length of at least 8
    score += has_upper ? 1 : 0;     // At least one uppercase letter
    score += has_lower ? 1 : 0;     // At least one lowercase letter
    score += has_digit ? 1 : 0;     // At least one digit
    score += has_special ? 1 : 0;   // At least one special character

    // Return the total strength score
    return score;
}

// Function to check the strength of the password
void check_password_strength(const char *password) {
    int score = calculate_strength_score(password);

    // Define strength categories based on score
    if (score < 3) {
        printf("Password Strength: Weak\n");
    } else if (score < 5) {
        printf("Password Strength: Moderate\n");
    } else {
        printf("Password Strength: Strong\n");
    }
}

// Main function to input password and check its strength
int main() {
    char password[100];
    
    printf("Enter your password to check its strength:\n");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character if present
    password[strcspn(password, "\n")] = 0;

    // Check the strength of the entered password
    check_password_strength(password);

    return 0;
}