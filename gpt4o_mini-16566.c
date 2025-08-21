//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check the strength of a password
int check_password_strength(const char *password) {
    int strength = 0; // Strength level starts at 0
    int length = strlen(password);

    // Checks for minimum length
    if (length >= 8) {
        strength++; // Increment strength for length
    } else {
        printf("Your password should be at least 8 characters long.\n");
    }

    // Check for uppercase letters
    int has_upper = 0;
    // Check for lowercase letters
    int has_lower = 0;
    // Check for digits
    int has_digit = 0;
    // Check for special characters
    int has_special = 0;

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

    // Increment strength based on character types present
    if (has_upper) strength++;
    if (has_lower) strength++;
    if (has_digit) strength++;
    if (has_special) strength++;

    // Output the evaluation of password strength
    if (strength == 1) {
        printf("Your password is weak. Consider making it stronger.\n");
    } else if (strength == 2) {
        printf("Your password is moderate. A bit more complexity would be beneficial.\n");
    } else if (strength == 3) {
        printf("Your password is strong. Well done!\n");
    } else if (strength == 4) {
        printf("Your password is very strong! Excellent choice!\n");
    } else {
        printf("There seems to be an error in password evaluation. Please try again.\n");
    }

    return strength;
}

// Main function to run the password strength checker
int main() {
    char password[128];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password: ");
    
    // Read the password from standard input
    if (fgets(password, sizeof(password), stdin)) {
        password[strcspn(password, "\n")] = 0; // Remove newline character
        
        printf("Evaluating your password...\n");
        check_password_strength(password);
    } else {
        printf("An error occurred while reading the password. Try again.\n");
    }

    printf("Thank you for using our Password Strength Checker!\n");

    return 0;
}