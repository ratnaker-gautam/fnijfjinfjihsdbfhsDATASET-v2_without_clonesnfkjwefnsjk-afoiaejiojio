//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: secure
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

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
    const char *special_characters = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/`~";
    while (*password) {
        if (strchr(special_characters, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int is_valid_length(const char *password) {
    size_t length = strlen(password);
    return length >= MIN_LENGTH && length <= MAX_LENGTH;
}

void check_password_strength(const char *password) {
    if (!is_valid_length(password)) {
        printf("Password must be between %d and %d characters.\n", MIN_LENGTH, MAX_LENGTH);
        return;
    }

    if (!has_uppercase(password)) {
        printf("Password must contain at least one uppercase letter.\n");
    }
    
    if (!has_lowercase(password)) {
        printf("Password must contain at least one lowercase letter.\n");
    }
    
    if (!has_digit(password)) {
        printf("Password must contain at least one digit.\n");
    }

    if (!has_special_char(password)) {
        printf("Password must contain at least one special character.\n");
    }

    // If it passes all checks
    if (has_uppercase(password) && has_lowercase(password) &&
        has_digit(password) && has_special_char(password)) {
        printf("Password is strong!\n");
    } else {
        printf("Password is weak, please create a stronger password.\n");
    }
}

int main() {
    char password[MAX_LENGTH + 1];

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove trailing newline from fgets
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }

    check_password_strength(password);

    return 0;
}