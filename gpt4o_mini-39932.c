//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check the strength of the password
int check_password_strength(const char *password) {
    int length = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    // Check characteristics of the password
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

    // Calculate strength score
    int score = 0;
    if (length >= 8) score++;
    if (has_upper) score++;
    if (has_lower) score++;
    if (has_digit) score++;
    if (has_special) score++;

    return score;
}

// Function to determine strength description based on score
const char* get_strength_description(int score) {
    switch (score) {
        case 0:
        case 1:
            return "Very Weak";
        case 2:
            return "Weak";
        case 3:
            return "Moderate";
        case 4:
            return "Strong";
        default:
            return "Unknown Strength";
    }
}

// Function to prompt user for password input
void get_password_input(char *password, int max_length) {
    printf("Enter a password (max %d characters): ", max_length - 1);
    fgets(password, max_length, stdin);
    password[strcspn(password, "\n")] = 0; // Remove the newline at the end
}

int main() {
    const int MAX_PASSWORD_LENGTH = 100;
    char password[MAX_PASSWORD_LENGTH];

    // Welcome message
    printf("Welcome to the Password Strength Checker!\n");
    
    // Get password from user
    get_password_input(password, MAX_PASSWORD_LENGTH);

    // Check password strength
    int strength_score = check_password_strength(password);
    const char *strength_description = get_strength_description(strength_score);

    // Display the results
    printf("Your password strength score is: %d\n", strength_score);
    printf("Password strength description: %s\n", strength_description);

    // Additional notes about password strength
    if (strength_score < 4) {
        printf("Consider using a longer password with a combination of uppercase, lowercase, digits, and special characters for better security.\n");
    } else {
        printf("Good job! Your password is strong enough.\n");
    }

    return 0;
}