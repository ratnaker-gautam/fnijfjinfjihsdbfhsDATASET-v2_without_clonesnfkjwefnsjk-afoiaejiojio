//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check password strength
const char* check_password_strength(const char* password) {
    int len = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;
    const char* special_characters = "!@#$%^&*()-_+=<>?/{}~|";

    // If password is too short
    if (len < 8) {
        return "Weak: Password must be at least 8 characters long.";
    }

    // Check for different character types
    for (int i = 0; i < len; i++) {
        if (isupper(password[i])) {
            has_upper = 1;
        }
        else if (islower(password[i])) {
            has_lower = 1;
        }
        else if (isdigit(password[i])) {
            has_digit = 1;
        }
        else if (strchr(special_characters, password[i])) {
            has_special = 1;
        }
    }

    // Evaluate the password strength
    if (has_upper && has_lower && has_digit && has_special) {
        return "Strong: Your password is strong.";
    } else if ((has_upper || has_lower) && (has_digit || has_special)) {
        return "Medium: Your password could be stronger.";
    } else {
        return "Weak: Try including a mix of upper, lower, digits, and special characters.";
    }
}

// Function to improve password checking feedback
void validate_common_passwords(const char* password) {
    const char* common_passwords[] = {
        "123456", "password", "123456789", "12345678", "12345",
        "1234567", "qwerty", "abc123", "football", "letmein",
        "monkey", "111111", "iloveyou", "admin", "welcome",
        "welcome123", "password1", NULL
    };
    
    for (int i = 0; common_passwords[i] != NULL; i++) {
        if (strcmp(password, common_passwords[i]) == 0) {
            printf("Weak: Your password has been found in common lists. Consider changing it.\n");
            return;
        }
    }
    
    printf("%s\n", check_password_strength(password));
}

int main() {
    char password[100];

    printf("Welcome to Password Strength Checker!\n");
    printf("Enter a password to check its strength: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove the newline character at the end if present
    password[strcspn(password, "\n")] = '\0';

    validate_common_passwords(password);

    return 0;
}