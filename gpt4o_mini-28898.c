//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: shape shifting
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function Declarations
int is_length_valid(const char *password);
int has_uppercase(const char *password);
int has_lowercase(const char *password);
int has_digit(const char *password);
int has_special_char(const char *password);
void evaluate_strength(const char *password);

int main() {
    char password[MAX_LENGTH + 1];

    printf("Welcome to the C Password Strength Checker! ✨\n");
    printf("Please enter your password (between %d and %d characters): ", MIN_LENGTH, MAX_LENGTH);
    
    // Get password input from the user
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character if present
    password[strcspn(password, "\n")] = 0;

    // Check for strength
    evaluate_strength(password);

    return 0;
}

// Function to check if password length is valid
int is_length_valid(const char *password) {
    int length = strlen(password);
    return length >= MIN_LENGTH && length <= MAX_LENGTH;
}

// Function to check for uppercase letters
int has_uppercase(const char *password) {
    while (*password) {
        if (isupper((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check for lowercase letters
int has_lowercase(const char *password) {
    while (*password) {
        if (islower((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check for digits
int has_digit(const char *password) {
    while (*password) {
        if (isdigit((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check for special characters
int has_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{};:'\",.<>?/~`|\\";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to assess the strength of the password
void evaluate_strength(const char *password) {
    int score = 0;
    
    if (!is_length_valid(password)) {
        printf("🚫 Password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
        return;
    } else {
        score++;
    }

    if (has_uppercase(password)) {
        score++;
    } else {
        printf("🔒 Add at least one uppercase letter.\n");
    }

    if (has_lowercase(password)) {
        score++;
    } else {
        printf("🔒 Add at least one lowercase letter.\n");
    }

    if (has_digit(password)) {
        score++;
    } else {
        printf("🔒 Add at least one digit.\n");
    }

    if (has_special_char(password)) {
        score++;
    } else {
        printf("🔒 Add at least one special character.\n");
    }

    // Displaying strength based on score
    switch (score) {
        case 0: 
        case 1: 
            printf("💔 Password strength: Very Weak\n");
            break;
        case 2: 
            printf("😉 Password strength: Weak\n");
            break;
        case 3: 
            printf("👍 Password strength: Medium\n");
            break;
        case 4:
            printf("🌟 Password strength: Strong\n");
            break;
        case 5:
            printf("✨ Password strength: Very Strong\n");
            break;
        default:
            printf("🤔 Unusual error in password strength evaluation.\n");
            break;
    }
}