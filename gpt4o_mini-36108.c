//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: ultraprecise
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function prototypes
bool has_minimum_length(const char *password);
bool has_uppercase(const char *password);
bool has_lowercase(const char *password);
bool has_digit(const char *password);
bool has_special_char(const char *password);
bool is_secure_password(const char *password);
void check_password_strength(const char *password);

// Main function
int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter a password to evaluate its strength:\n");
    
    // Input password
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    
    // Remove newline character if present
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }

    // Check password strength
    check_password_strength(password);
 
    return 0;
}

// Function to check if password meets minimum length requirement
bool has_minimum_length(const char *password) {
    return strlen(password) >= 8;
}

// Function to check for at least one uppercase letter
bool has_uppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return true;
        }
        password++;
    }
    return false;
}

// Function to check for at least one lowercase letter
bool has_lowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return true;
        }
        password++;
    }
    return false;
}

// Function to check for at least one digit
bool has_digit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return true;
        }
        password++;
    }
    return false;
}

// Function to check for at least one special character
bool has_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return true;
        }
        password++;
    }
    return false;
}

// Function to determine if a password is secure
bool is_secure_password(const char *password) {
    return has_minimum_length(password) &&
           has_uppercase(password) &&
           has_lowercase(password) &&
           has_digit(password) &&
           has_special_char(password);
}

// Function to display password strength feedback
void check_password_strength(const char *password) {
    if (is_secure_password(password)) {
        printf("Your password is strong! Good job!\n");
    } else {
        printf("Your password is weak. Here are some suggestions to make it stronger:\n");
        if (!has_minimum_length(password)) {
            printf("- At least 8 characters long.\n");
        }
        if (!has_uppercase(password)) {
            printf("- Include at least one uppercase letter.\n");
        }
        if (!has_lowercase(password)) {
            printf("- Include at least one lowercase letter.\n");
        }
        if (!has_digit(password)) {
            printf("- Include at least one digit.\n");
        }
        if (!has_special_char(password)) {
            printf("- Include at least one special character (!@#$%^&*()-_=+[]{}|;:'\",.<>?/).\n");
        }
    }
}