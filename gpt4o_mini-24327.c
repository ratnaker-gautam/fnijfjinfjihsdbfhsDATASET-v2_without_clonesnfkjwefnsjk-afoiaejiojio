//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

void display_welcome_message() {
    printf("*********************************************\n");
    printf("*          Welcome to the Password         *\n");
    printf("*              Strength Checker             *\n");
    printf("*********************************************\n");
}

int check_length(const char *password) {
    int len = strlen(password);
    return len >= MIN_LENGTH && len <= MAX_LENGTH;
}

int has_uppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1; // Has an uppercase letter
        }
        password++;
    }
    return 0; // No uppercase letter found
}

int has_lowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1; // Has a lowercase letter
        }
        password++;
    }
    return 0; // No lowercase letter found
}

int has_digit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1; // Has a digit
        }
        password++;
    }
    return 0; // No digit found
}

int has_special_char(const char *password) {
    char special_chars[] = "!@#$%^&*()-_=+[]{}|;:,.<>?";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return 1; // Has a special character
        }
        password++;
    }
    return 0; // No special character found
}

int check_password_strength(const char *password) {
    if (!check_length(password)) {
        printf("Password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
        return 0;
    }
    if (!has_uppercase(password)) {
        printf("Password must contain at least one uppercase letter.\n");
        return 0;
    }
    if (!has_lowercase(password)) {
        printf("Password must contain at least one lowercase letter.\n");
        return 0;
    }
    if (!has_digit(password)) {
        printf("Password must contain at least one digit.\n");
        return 0;
    }
    if (!has_special_char(password)) {
        printf("Password must contain at least one special character.\n");
        return 0;
    }
    return 1; // Password is strong
}

void display_strength_result(int strength) {
    if (strength) {
        printf("Congratulations! Your password is strong!\n");
    } else {
        printf("Your password did not meet the strength criteria. Please try again.\n");
    }
}

int main() {
    char password[MAX_LENGTH + 1]; // +1 for null terminator

    display_welcome_message();

    printf("Please enter your password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove trailing newline character from fgets
    password[strcspn(password, "\n")] = 0;

    int strength = check_password_strength(password);
    display_strength_result(strength);

    return 0;
}