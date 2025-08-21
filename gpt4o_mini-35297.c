//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Claude Shannon
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function prototypes
int has_uppercase(const char *password);
int has_lowercase(const char *password);
int has_digit(const char *password);
int has_special_char(const char *password);
int is_length_valid(const char *password);
const char *check_password_strength(const char *password);

int main() {
    char password[256];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter a password to check its strength:\n");

    // Read password from user
    fgets(password, sizeof(password), stdin);
    // Remove newline character from fgets
    password[strcspn(password, "\n")] = 0;

    // Check the password strength and provide feedback
    const char *strength = check_password_strength(password);
    printf("Your password strength is: %s\n", strength);
    
    return 0;
}

// Function to check if the password has at least one uppercase letter
int has_uppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check if the password has at least one lowercase letter
int has_lowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check if the password has at least one digit
int has_digit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check if the password has at least one special character
int has_special_char(const char *password) {
    const char special_chars[] = "!@#$%^&*()-+";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check if the password length is valid
int is_length_valid(const char *password) {
    size_t length = strlen(password);
    return (length >= MIN_LENGTH && length <= MAX_LENGTH);
}

// Function to check the entire password strength
const char *check_password_strength(const char *password) {
    if (!is_length_valid(password)) {
        return "Weak: Password must be between 8 and 20 characters.";
    }
    if (!has_uppercase(password)) {
        return "Weak: Password must have at least one uppercase letter.";
    }
    if (!has_lowercase(password)) {
        return "Weak: Password must have at least one lowercase letter.";
    }
    if (!has_digit(password)) {
        return "Weak: Password must have at least one digit.";
    }
    if (!has_special_char(password)) {
        return "Weak: Password must have at least one special character.";
    }

    return "Strong: Your password is strong!";
}