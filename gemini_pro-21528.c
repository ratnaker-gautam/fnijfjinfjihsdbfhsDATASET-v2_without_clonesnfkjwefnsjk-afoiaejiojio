//GEMINI-pro DATASET v1.0 Category: Password Strength Checker ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the minimum password length.
#define MIN_PASSWORD_LENGTH 8

// Define the maximum password length.
#define MAX_PASSWORD_LENGTH 64

// Define the character classes that a password must contain.
#define CHARACTER_CLASS_LOWERCASE 0x01
#define CHARACTER_CLASS_UPPERCASE 0x02
#define CHARACTER_CLASS_NUMERIC 0x04
#define CHARACTER_CLASS_SYMBOL 0x08

// Define the strength levels of a password.
#define PASSWORD_STRENGTH_WEAK 0
#define PASSWORD_STRENGTH_MEDIUM 1
#define PASSWORD_STRENGTH_STRONG 2

// Function to check if a character is lowercase.
int is_lowercase(char character) {
    return character >= 'a' && character <= 'z';
}

// Function to check if a character is uppercase.
int is_uppercase(char character) {
    return character >= 'A' && character <= 'Z';
}

// Function to check if a character is numeric.
int is_numeric(char character) {
    return character >= '0' && character <= '9';
}

// Function to check if a character is a symbol.
int is_symbol(char character) {
    return !is_lowercase(character) && !is_uppercase(character) && !is_numeric(character);
}

// Function to calculate the strength of a password.
int calculate_password_strength(char *password) {
    // Initialize the strength of the password to weak.
    int strength = PASSWORD_STRENGTH_WEAK;

    // Check if the password is at least the minimum length.
    if (strlen(password) < MIN_PASSWORD_LENGTH) {
        return strength;
    }

    // Check if the password is at most the maximum length.
    if (strlen(password) > MAX_PASSWORD_LENGTH) {
        return strength;
    }

    // Check if the password contains at least one lowercase character.
    int has_lowercase = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (is_lowercase(password[i])) {
            has_lowercase = 1;
            break;
        }
    }

    // Check if the password contains at least one uppercase character.
    int has_uppercase = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (is_uppercase(password[i])) {
            has_uppercase = 1;
            break;
        }
    }

    // Check if the password contains at least one numeric character.
    int has_numeric = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (is_numeric(password[i])) {
            has_numeric = 1;
            break;
        }
    }

    // Check if the password contains at least one symbol.
    int has_symbol = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (is_symbol(password[i])) {
            has_symbol = 1;
            break;
        }
    }

    // Increment the strength of the password if it contains at least one lowercase character.
    if (has_lowercase) {
        strength++;
    }

    // Increment the strength of the password if it contains at least one uppercase character.
    if (has_uppercase) {
        strength++;
    }

    // Increment the strength of the password if it contains at least one numeric character.
    if (has_numeric) {
        strength++;
    }

    // Increment the strength of the password if it contains at least one symbol.
    if (has_symbol) {
        strength++;
    }

    // Return the strength of the password.
    return strength;
}

// Function to test the password strength checker.
void test_password_strength_checker() {
    // Define some test passwords.
    char *passwords[] = {
        "password",
        "Password123",
        "password123",
        "Password123!",
        "Password123!@#$"
    };

    // Calculate the strength of each test password.
    int strengths[] = {
        PASSWORD_STRENGTH_WEAK,
        PASSWORD_STRENGTH_MEDIUM,
        PASSWORD_STRENGTH_MEDIUM,
        PASSWORD_STRENGTH_STRONG,
        PASSWORD_STRENGTH_STRONG
    };

    // Print the results.
    for (int i = 0; i < 5; i++) {
        printf("Password: %s\n", passwords[i]);
        printf("Strength: %d\n", calculate_password_strength(passwords[i]));
        printf("Expected Strength: %d\n", strengths[i]);
        printf("\n");
    }
}

// Main function.
int main() {
    // Test the password strength checker.
    test_password_strength_checker();

    return 0;
}