//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
int check_length(const char *password);
int check_uppercase(const char *password);
int check_lowercase(const char *password);
int check_digits(const char *password);
int check_special_characters(const char *password);
int evaluate_strength(const char *password);

// Define the minimum password length
#define MIN_LENGTH 8

// Special characters for password strength evaluation
const char *special_chars = "!@#$%^&*()-_+=<>?";

// Main function
int main() {
    char password[256];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Enter your password: ");
    
    // Read the password input
    if (fgets(password, sizeof(password), stdin) == NULL) {
        fprintf(stderr, "Error reading password.\n");
        return EXIT_FAILURE;
    }

    // Remove the newline character if present
    password[strcspn(password, "\n")] = 0;

    // Evaluate the password strength
    int strength = evaluate_strength(password);

    // Output the strength level
    switch (strength) {
        case 0:
            printf("Password Strength: Very Weak\n");
            break;
        case 1:
            printf("Password Strength: Weak\n");
            break;
        case 2:
            printf("Password Strength: Moderate\n");
            break;
        case 3:
            printf("Password Strength: Strong\n");
            break;
        case 4:
            printf("Password Strength: Very Strong\n");
            break;
        default:
            printf("Error evaluating password strength.\n");
            return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

// Check if the password meets minimum length requirement
int check_length(const char *password) {
    return strlen(password) >= MIN_LENGTH;
}

// Check if the password contains at least one uppercase letter
int check_uppercase(const char *password) {
    while (*password) {
        if (isupper((unsigned char) *password)) {
            return 1; // Found an uppercase letter
        }
        password++;
    }
    return 0; // No uppercase letter found
}

// Check if the password contains at least one lowercase letter
int check_lowercase(const char *password) {
    while (*password) {
        if (islower((unsigned char) *password)) {
            return 1; // Found a lowercase letter
        }
        password++;
    }
    return 0; // No lowercase letter found
}

// Check if the password contains at least one digit
int check_digits(const char *password) {
    while (*password) {
        if (isdigit((unsigned char) *password)) {
            return 1; // Found a digit
        }
        password++;
    }
    return 0; // No digit found
}

// Check if the password contains at least one special character
int check_special_characters(const char *password) {
    while (*password) {
        if (strchr(special_chars, *password)) {
            return 1; // Found a special character
        }
        password++;
    }
    return 0; // No special character found
}

// Evaluate the overall strength of the password
int evaluate_strength(const char *password) {
    int score = 0;

    // Increase score for each criteria met
    if (check_length(password)) score++;
    if (check_uppercase(password)) score++;
    if (check_lowercase(password)) score++;
    if (check_digits(password)) score++;
    if (check_special_characters(password)) score++;

    // Return the score as strength level
    return score - 1; // Adjust score to match the strength levels [0, 4]
}