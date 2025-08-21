//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: single-threaded
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function to check password strength
const char* check_password_strength(const char* password) {
    int length = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    // List of special characters
    const char* special_characters = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/";

    // Check each character in the password
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_upper = 1;
        } else if (islower(password[i])) {
            has_lower = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else if (strchr(special_characters, password[i]) != NULL) {
            has_special = 1;
        }
    }

    // Evaluate strength based on criteria
    if (length < 8) {
        return "Weak: Password is too short. It should be at least 8 characters long.";
    }
    if (!has_upper || !has_lower || !has_digit || !has_special) {
        return "Weak: Password must contain upper and lower case letters, digits, and special characters.";
    }
    if (length >= 12 && has_upper && has_lower && has_digit && has_special) {
        return "Strong: Great job! Your password is strong.";
    }
    return "Moderate: Your password is okay, but could be stronger.";
}

// Main function to drive the password strength checker
int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (max %d characters): ", MAX_PASSWORD_LENGTH - 1);
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    // Remove newline character from fgets input
    password[strcspn(password, "\n")] = 0; 

    // Check password strength and print result
    const char* result = check_password_strength(password);
    printf("%s\n", result);

    return 0;
}