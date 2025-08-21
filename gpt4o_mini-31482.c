//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function to check if the password contains upper case characters
int has_upper(const char *password) {
    while (*password) {
        if (isupper((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check if the password contains lower case characters
int has_lower(const char *password) {
    while (*password) {
        if (islower((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check if the password contains digits
int has_digit(const char *password) {
    while (*password) {
        if (isdigit((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check if the password contains special characters
int has_special(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{}|;:',.<>?";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

// Function to check the length of the password
int is_valid_length(const char *password) {
    int len = strlen(password);
    return (len >= MIN_LENGTH && len <= MAX_LENGTH);
}

// Function to check password strength
void check_password_strength(const char *password) {
    if (!is_valid_length(password)) {
        printf("Password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
        return;
    }
    int strength_score = 0;

    if (has_upper(password)) {
        strength_score++;
    }
    if (has_lower(password)) {
        strength_score++;
    }
    if (has_digit(password)) {
        strength_score++;
    }
    if (has_special(password)) {
        strength_score++;
    }

    switch (strength_score) {
        case 1:
            printf("Weak password. Consider adding more variety.\n");
            break;
        case 2:
            printf("Moderate password. Try adding some special characters.\n");
            break;
        case 3:
            printf("Strong password! Keep it secure!\n");
            break;
        case 4:
            printf("Very Strong password! Excellent choice!\n");
            break;
        default:
            printf("Something went wrong in the analysis.\n");
            break;
    }
}

int main() {
    char password[MAX_LENGTH + 1];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (8 to 20 characters): ");
    fgets(password, sizeof(password), stdin);

    // Remove newline character if present
    password[strcspn(password, "\n")] = 0;

    check_password_strength(password);

    return 0;
}