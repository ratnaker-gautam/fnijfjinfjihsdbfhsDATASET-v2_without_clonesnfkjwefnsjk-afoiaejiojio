//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: portable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100
#define MIN_PASSWORD_LENGTH 8

// Function to check password strength
const char* check_password_strength(const char *password) {
    int length = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;
    const char special_characters[] = "!@#$%^&*()-_=+[]{}|;:,.<>?/`~";

    if (length < MIN_PASSWORD_LENGTH) {
        return "Weak: Password too short";
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_upper = 1;
        } else if (islower(password[i])) {
            has_lower = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else if (strchr(special_characters, password[i])) {
            has_special = 1;
        }
    }

    if (has_upper && has_lower && has_digit && has_special) {
        return "Strong: Password meets all criteria";
    } 
    else if ((has_upper || has_lower) && (has_digit || has_special)) {
        return "Moderate: Password is partially strong";
    }

    return "Weak: Password must include upper, lower, digit, and special characters";
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Password Strength Checker\n");
    printf("=========================\n");
    
    while (1) {
        printf("Enter password (or 'exit' to quit): ");
        fgets(password, MAX_PASSWORD_LENGTH, stdin);
        
        // Remove newline character from input if present
        password[strcspn(password, "\n")] = 0;

        // Check for exit command
        if (strcmp(password, "exit") == 0) {
            break;
        }

        const char* result = check_password_strength(password);
        printf("%s\n", result);
    }

    printf("Exiting Password Strength Checker. Goodbye!\n");
    return 0;
}