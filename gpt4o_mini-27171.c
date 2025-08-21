//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

int check_length(const char *password) {
    int length = strlen(password);
    return length >= MIN_LENGTH && length <= MAX_LENGTH;
}

int check_uppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
            return 1; // Found an uppercase letter
        }
        password++;
    }
    return 0; // No uppercase letters found
}

int check_lowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1; // Found a lowercase letter
        }
        password++;
    }
    return 0; // No lowercase letters found
}

int check_digit(const char *password) {
    while (*password) {
        if (isdigit(*password)) {
            return 1; // Found a digit
        }
        password++;
    }
    return 0; // No digits found
}

int check_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/`~";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return 1; // Found a special character
        }
        password++;
    }
    return 0; // No special characters found
}

void evaluate_password_strength(const char *password) {
    int length_check = check_length(password);
    int upper_check = check_uppercase(password);
    int lower_check = check_lowercase(password);
    int digit_check = check_digit(password);
    int special_check = check_special_char(password);

    if (length_check && upper_check && lower_check && digit_check && special_check) {
        printf("Password is strong.\n");
    } else if (length_check && ((upper_check && lower_check) || (upper_check && digit_check) || (lower_check && digit_check))) {
        printf("Password is moderate.\n");
    } else {
        printf("Password is weak. Consider adding more characters, or combinations of letters, digits, and symbols.\n");
    }
}

int main() {
    char password[MAX_LENGTH + 1];

    printf("Enter your password (8-20 characters): ");
    fgets(password, sizeof(password), stdin);
    
    // Remove trailing newline character if present
    password[strcspn(password, "\n")] = 0;

    evaluate_password_strength(password);

    return 0;
}