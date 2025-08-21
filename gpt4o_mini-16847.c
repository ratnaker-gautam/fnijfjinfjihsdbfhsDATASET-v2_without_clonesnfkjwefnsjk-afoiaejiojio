//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int check_length(const char *password) {
    return strlen(password) >= 8; // Minimum length of 8 characters
}

int check_upper(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int check_lower(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int check_digit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int check_special(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

void check_password_strength(const char *password) {
    int length = check_length(password);
    int upper = check_upper(password);
    int lower = check_lower(password);
    int digit = check_digit(password);
    int special = check_special(password);

    int strength_score = length + upper + lower + digit + special;

    printf("Password Strength Check Results:\n");
    printf("Length (>=8): %s\n", length ? "Valid" : "Invalid");
    printf("Uppercase Letters: %s\n", upper ? "Valid" : "Invalid");
    printf("Lowercase Letters: %s\n", lower ? "Valid" : "Invalid");
    printf("Digits: %s\n", digit ? "Valid" : "Invalid");
    printf("Special Characters: %s\n", special ? "Valid" : "Invalid");

    if (strength_score == 5) {
        printf("Password is Strong!\n");
    } else if (strength_score >= 3) {
        printf("Password is Moderate.\n");
    } else {
        printf("Password is Weak!\n");
    }
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    if (fgets(password, sizeof(password), stdin) != NULL) {
        // Remove newline character from fgets
        password[strcspn(password, "\n")] = '\0';

        check_password_strength(password);
    } else {
        printf("Error reading password.\n");
    }

    return 0;
}