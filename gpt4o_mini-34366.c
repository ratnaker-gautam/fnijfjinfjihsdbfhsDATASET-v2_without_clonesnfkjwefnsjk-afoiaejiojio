//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
int check_length(const char *password);
int check_uppercase(const char *password);
int check_lowercase(const char *password);
int check_digit(const char *password);
int check_special(const char *password);
const char* password_strength(const char *password);

int main() {
    // Introduce the program
    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password: ");

    // Read password from user
    char password[256];
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from fgets
    password[strcspn(password, "\n")] = 0;

    // Check password strength
    const char* strength = password_strength(password);
    
    // Display result
    printf("Your password strength is: %s\n", strength);
    return 0;
}

// Function to check length of password
int check_length(const char *password) {
    return strlen(password) >= 8; // Minimum length 8
}

// Function to check for uppercase letters
int check_uppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check for lowercase letters
int check_lowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check for digits
int check_digit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check for special characters
int check_special(const char *password) {
    const char *special_chars = "!@#$%^&*()-_+=<>?";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to determine password strength
const char* password_strength(const char *password) {
    int score = 0;
    
    // Check various criteria
    score += check_length(password);
    score += check_uppercase(password);
    score += check_lowercase(password);
    score += check_digit(password);
    score += check_special(password);
    
    // Determine strength based on score
    if (score >= 4) {
        return "Strong";
    } else if (score == 3) {
        return "Moderate";
    } else {
        return "Weak";
    }
}