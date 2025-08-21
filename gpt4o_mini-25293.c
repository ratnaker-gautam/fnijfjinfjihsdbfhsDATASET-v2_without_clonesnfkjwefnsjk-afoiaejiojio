//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 12
#define MAX_LENGTH 20
#define STRONG_PASSWORD 3
#define WEAK_PASSWORD 0

// Function to check the strength of the password
int check_password_strength(const char *password) {
    int length = strlen(password);
    
    // Length check
    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        printf("Your password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
        return WEAK_PASSWORD;
    }

    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;
    
    // Scan each character of the password
    for (int i = 0; i < length; i++) {
        char ch = password[i];
        
        if (isupper(ch)) has_upper = 1;
        else if (islower(ch)) has_lower = 1;
        else if (isdigit(ch)) has_digit = 1;
        else if (ispunct(ch)) has_special = 1;  // Any punctuation is considered as a special character
    }

    // Evaluation of password strength
    int strength = 0;
    strength += has_upper;
    strength += has_lower;
    strength += has_digit;
    strength += has_special;

    return (strength >= STRONG_PASSWORD) ? 1 : WEAK_PASSWORD;
}

// Function to provide feedback based on strength
void provide_strength_feedback(int strength) {
    if (strength == 1) {
        printf("Your password is strong! Well done.\n");
    } else if (strength == WEAK_PASSWORD) {
        printf("Your password is weak. Consider using a mix of upper and lower case letters, numbers, and special characters.\n");
    } else {
        printf("An unforeseen error occurred, panic mode initiated!\n");
    }
}

// Main function
int main() {
    char password[MAX_LENGTH + 1]; // Buffer for password input
    
    printf("===========================================\n");
    printf("  PASScode : The Ultimate Password Checker  \n");
    printf("===========================================\n");
    printf("Secure your digital fortress by choosing a strong password!\n");
    
    while (1) {
        printf("Enter your proposed password (or type 'exit' to quit): ");
        fgets(password, sizeof(password), stdin);
        
        // Remove newline character from fgets
        password[strcspn(password, "\n")] = 0;

        // Exit condition
        if (strcmp(password, "exit") == 0) {
            printf("Exiting with trepidation... Stay safe!\n");
            break;
        }

        // Checking password strength
        int strength = check_password_strength(password);
        provide_strength_feedback(strength);
        
        printf("\n"); // New line for better readability in the loop
    }

    return 0;
}