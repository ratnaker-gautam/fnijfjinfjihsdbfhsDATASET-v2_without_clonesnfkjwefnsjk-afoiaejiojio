//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function to check password strength
void check_password_strength(char *password) {
    int length_score = 0, upper_score = 0, lower_score = 0, digit_score = 0, special_score = 0;
    int special_characters = 0;
    int length = strlen(password);
    
    // Check length
    if (length >= 8 && length <= 12) {
        length_score = 1; // Medium length
    } else if (length > 12) {
        length_score = 2; // Strong length
    } else {
        length_score = 0; // Weak length
    }
    
    // Check for character types
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            upper_score = 1; // At least one uppercase letter
        }
        if (islower(password[i])) {
            lower_score = 1; // At least one lowercase letter
        }
        if (isdigit(password[i])) {
            digit_score = 1; // At least one digit
        }
        if (ispunct(password[i])) {
            special_score = 1; // At least one special character
        }
    }

    // Count special characters for more granularity
    for (int i = 0; i < length; i++) {
        if (ispunct(password[i])) {
            special_characters++;
        }
    }

    // Determine overall strength
    int total_score = length_score + upper_score + lower_score + digit_score + special_score;
    
    printf("Password Strength Evaluation:\n");
    printf("Length Score: %d\n", length_score);
    printf("Uppercase Letters: %s\n", upper_score ? "Yes" : "No");
    printf("Lowercase Letters: %s\n", lower_score ? "Yes" : "No");
    printf("Digits: %s\n", digit_score ? "Yes" : "No");
    printf("Special Characters: %s (%d found)\n", special_score ? "Yes" : "No", special_characters);

    // Output overall assessment
    if (total_score < 2) {
        printf("Overall Strength: Weak\n");
    } else if (total_score < 4) {
        printf("Overall Strength: Medium\n");
    } else {
        printf("Overall Strength: Strong\n");
    }
}

// Main function
int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    // Remove newline character from fgets
    password[strcspn(password, "\n")] = 0;

    check_password_strength(password);

    return 0;
}