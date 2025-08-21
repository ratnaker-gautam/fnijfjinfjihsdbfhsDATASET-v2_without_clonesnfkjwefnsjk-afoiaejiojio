//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

// Function to check the length of the password
bool check_length(const char *password) {
    return strlen(password) >= 8; // Minimum length is 8 characters
}

// Function to check for uppercase letters
bool has_uppercase(const char *password) {
    while (*password) {
        if (isupper((unsigned char)*password)) {
            return true;
        }
        password++;
    }
    return false;
}

// Function to check for lowercase letters
bool has_lowercase(const char *password) {
    while (*password) {
        if (islower((unsigned char)*password)) {
            return true;
        }
        password++;
    }
    return false;
}

// Function to check for digits
bool has_digit(const char *password) {
    while (*password) {
        if (isdigit((unsigned char)*password)) {
            return true;
        }
        password++;
    }
    return false;
}

// Function to check for special characters
bool has_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-_+=<>?";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return true;
        }
        password++;
    }
    return false;
}

// Function to evaluate the strength of the password
const char* evaluate_strength(const char *password) {
    if (!check_length(password)) {
        return "Weak: Password must be at least 8 characters long.";
    }
    if (!has_uppercase(password)) {
        return "Weak: Password must contain at least one uppercase letter.";
    }
    if (!has_lowercase(password)) {
        return "Weak: Password must contain at least one lowercase letter.";
    }
    if (!has_digit(password)) {
        return "Weak: Password must contain at least one digit.";
    }
    if (!has_special_char(password)) {
        return "Weak: Password must contain at least one special character.";
    }
    return "Strong: Password is strong.";
}

// Main function
int main() {
    char password[100];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (maximum 99 characters): ");
    fgets(password, sizeof(password), stdin);
    
    // Remove the newline character from the input
    password[strcspn(password, "\n")] = 0;

    // Evaluate the strength of the password
    const char* strength = evaluate_strength(password);
    printf("%s\n", strength);

    return 0;
}