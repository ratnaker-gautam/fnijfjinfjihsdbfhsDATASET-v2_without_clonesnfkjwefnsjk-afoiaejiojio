//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

int has_uppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int has_lowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int has_digit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int has_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{};:,.<>?";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int is_valid_length(const char *password) {
    return strlen(password) >= 8;
}

int password_strength(const char *password) {
    if (!is_valid_length(password)) {
        return 0; // Weak
    }
    if (!has_uppercase(password) || !has_lowercase(password) || !has_digit(password) || !has_special_char(password)) {
        return 1; // Medium
    }
    return 2; // Strong
}

const char* strength_to_string(int strength) {
    switch (strength) {
        case 0: return "Weak: Password must be at least 8 characters long.";
        case 1: return "Medium: Consider using a mix of upper case, lower case, digits, and special characters.";
        case 2: return "Strong: Excellent password! You're safe and secure.";
        default: return "Unknown strength.";
    }
}

void display_strength(const char *password) {
    int strength = password_strength(password);
    printf("Password: '%s' | Strength: %s\n", password, strength_to_string(strength));
}

void print_instructions() {
    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password. It should have:\n");
    printf("- At least 8 characters.\n");
    printf("- At least one uppercase letter.\n");
    printf("- At least one lowercase letter.\n");
    printf("- At least one digit.\n");
    printf("- At least one special character from !@#$%^&*()-_=+[]{};:,.<>?\n");
    printf("\nEnter 'exit' to quit the program.\n\n");
}

int main() {
    char password[MAX_LENGTH];

    print_instructions();

    while (1) {
        printf("Enter password: ");
        fgets(password, MAX_LENGTH, stdin);
        
        // Remove newline character if present
        size_t len = strlen(password);
        if (len > 0 && password[len - 1] == '\n') {
            password[len - 1] = '\0';
        }

        if (strcmp(password, "exit") == 0) {
            printf("Exiting Password Strength Checker. Stay safe!\n");
            break;
        }

        display_strength(password);
        printf("\n");
    }

    return 0;
}