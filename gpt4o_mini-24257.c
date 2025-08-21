//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function to check if the password contains at least one uppercase letter
int has_uppercase(const char *password) {
    while (*password) {
        if (isupper((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check if the password contains at least one lowercase letter
int has_lowercase(const char *password) {
    while (*password) {
        if (islower((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check if the password contains at least one digit
int has_digit(const char *password) {
    while (*password) {
        if (isdigit((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check if the password contains at least one special character
int has_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/`~";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Main function to check password strength
void check_password_strength(const char *password) {
    int length = strlen(password);
    
    // Check for minimum and maximum length
    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        printf("Password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
        return;
    }
    
    // Check for different character types
    if (!has_uppercase(password)) {
        printf("Password must contain at least one uppercase letter.\n");
    }
    if (!has_lowercase(password)) {
        printf("Password must contain at least one lowercase letter.\n");
    }
    if (!has_digit(password)) {
        printf("Password must contain at least one digit.\n");
    }
    if (!has_special_char(password)) {
        printf("Password must contain at least one special character.\n");
    }
    
    // If all conditions are met, the password is strong
    if (has_uppercase(password) && has_lowercase(password) && 
        has_digit(password) && has_special_char(password)) {
        printf("Password is strong!\n");
    } else {
        printf("Password is weak. Please consider making it stronger!\n");
    }
}

int main() {
    char password[50];
    
    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (8-20 characters): ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character if present
    password[strcspn(password, "\n")] = 0;
    
    // Check password strength
    check_password_strength(password);
    
    return 0;
}