//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20
#define ERROR_MSG "Your password must have at least one uppercase letter, one lowercase letter, one digit, and one special character."

// Function prototypes
int has_lowercase(const char *password);
int has_uppercase(const char *password);
int has_digit(const char *password);
int has_special_char(const char *password);
int is_valid_length(const char *password);
void check_password_strength(const char *password);

int main() {
    char password[MAX_LENGTH + 1];
    
    printf("Welcome to the Mind-Bending Password Strength Checker!\n");
    printf("Please enter your password: ");
    
    // Read password from user
    fgets(password, sizeof(password), stdin);
    
    // Remove the trailing newline character
    password[strcspn(password, "\n")] = 0;
    
    check_password_strength(password);
    
    return 0;
}

// Check if password has at least one lowercase letter
int has_lowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1;
        }
        password++;
    }
    return 0; // No lowercase letter found
}

// Check if password has at least one uppercase letter
int has_uppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1;
        }
        password++;
    }
    return 0; // No uppercase letter found
}

// Check if password has at least one digit
int has_digit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1;
        }
        password++;
    }
    return 0; // No digit found
}

// Check if password has at least one special character
int has_special_char(const char *password) {
    const char *special_characters = "!@#$%^&*()-_=+[]{}|;:',<.>/?`~";
    while (*password) {
        if (strchr(special_characters, *password) != NULL) {
            return 1;
        }
        password++;
    }
    return 0; // No special character found
}

// Validate the length of the password
int is_valid_length(const char *password) {
    size_t length = strlen(password);
    return (length >= MIN_LENGTH && length <= MAX_LENGTH);
}

// Check password strength based on different criteria
void check_password_strength(const char *password) {
    if (!is_valid_length(password)) {
        printf("ERROR: Password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
    } else if (!has_lowercase(password) || !has_uppercase(password) || !has_digit(password) || !has_special_char(password)) {
        printf("ERROR: %s\n", ERROR_MSG);
    } else {
        printf("Congratulations! Your password is strong enough!\n");
    }
}