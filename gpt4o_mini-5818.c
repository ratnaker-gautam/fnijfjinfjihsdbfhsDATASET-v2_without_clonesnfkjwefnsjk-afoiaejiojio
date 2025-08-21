//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to check the strength of the password
int password_strength(const char *password) {
    int length = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    // Check each character in the password
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_upper = 1;
        } else if (islower(password[i])) {
            has_lower = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else if (ispunct(password[i])) {
            has_special = 1;
        }
    }

    // Calculate the password strength score
    int score = 0;
    if (length >= 8) score++; // At least 8 characters
    if (has_upper) score++;   // At least one uppercase character
    if (has_lower) score++;   // At least one lowercase character
    if (has_digit) score++;   // At least one digit
    if (has_special) score++; // At least one special character

    return score;
}

// Function to provide strength feedback based on score
void strength_feedback(int score) {
    switch (score) {
        case 0:
        case 1:
            printf("Password is very weak. Please incorporate more complexity.\n");
            break;
        case 2:
            printf("Password is weak. Consider adding more diverse character types.\n");
            break;
        case 3:
            printf("Password is moderate. Strengthen it further for better security.\n");
            break;
        case 4:
        case 5:
            printf("Password is strong! Well done!\n");
            break;
        default:
            printf("Unexpected error in password strength calculation.\n");
            break;
    }
}

// Main function
int main() {
    char password[100];
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    // Remove trailing newline character from fgets
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }

    // Check password strength
    int strength_score = password_strength(password);

    // Display the results
    printf("Your password strength score: %d\n", strength_score);
    strength_feedback(strength_score);

    return 0;
}