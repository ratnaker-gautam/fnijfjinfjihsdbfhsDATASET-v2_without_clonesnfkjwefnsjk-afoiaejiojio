//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: creative
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function to check password strength
const char* check_password_strength(const char* password) {
    int length = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    if (length < 8) {
        return "TOO WEAK! Your password must be at least 8 characters long.";
    }

    for (int i = 0; i < length; ++i) {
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

    if (has_upper && has_lower && has_digit && has_special) {
        return "STRONG! Your password is rock solid!";
    }
    if ((has_upper && has_lower && has_digit) || (has_upper && has_lower && has_special)) {
        return "MEDIUM! Your password is decent but could use some special characters.";
    }
    if (has_upper || has_lower || has_digit || has_special) {
        return "WEAK! Try to combine upper, lower, numbers, and symbols.";
    }

    return "INVALID! Your password should have at least one character.";
}

// Main function
int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (maximum %d characters): ", MAX_PASSWORD_LENGTH - 1);
    
    // Get user input
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character if present
    password[strcspn(password, "\n")] = 0;

    // Display password strength
    const char* strength_message = check_password_strength(password);
    printf("%s\n", strength_message);

    // Suggestions for improvement
    if (strstr(strength_message, "TOO WEAK")) {
        printf("Suggestion: Consider adding at least 8 characters with a mix of letters, numbers, and symbols.\n");
    } else if (strstr(strength_message, "WEAK")) {
        printf("Suggestion: Mix upper-case letters, lower-case letters, numbers, and special characters for a stronger password.\n");
    } else if (strstr(strength_message, "MEDIUM")) {
        printf("Suggestion: Try to include special characters to make your password stronger!\n");
    } else {
        printf("Great job! Remember to keep your password safe and change it regularly!\n");
    }

    printf("Thank you for using the Password Strength Checker! Stay secure!\n");
    return 0;
}