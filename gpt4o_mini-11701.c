//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 128

int has_lowercase(const char *password) {
    while (*password) {
        if (islower(*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int has_uppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) {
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
    const char special_chars[] = "!@#$%^&*()-_=+[]{};:'\"\\|,.<>?/";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int is_valid_length(const char *password) {
    size_t len = strlen(password);
    return len >= MIN_LENGTH && len <= MAX_LENGTH;
}

int check_password_strength(const char *password) {
    if (!is_valid_length(password)) {
        return 0; // Invalid length
    }
    if (!has_lowercase(password)) {
        return 1; // Missing lowercase
    }
    if (!has_uppercase(password)) {
        return 2; // Missing uppercase
    }
    if (!has_digit(password)) {
        return 3; // Missing digit
    }
    if (!has_special_char(password)) {
        return 4; // Missing special character
    }
    return 5; // Strong password
}

void print_strength_message(int strength_code) {
    switch (strength_code) {
        case 0:
            printf("Password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
            break;
        case 1:
            printf("Password must contain at least one lowercase letter.\n");
            break;
        case 2:
            printf("Password must contain at least one uppercase letter.\n");
            break;
        case 3:
            printf("Password must contain at least one digit.\n");
            break;
        case 4:
            printf("Password must contain at least one special character.\n");
            break;
        case 5:
            printf("Password is strong!\n");
            break;
        default:
            printf("Unexpected error occurred.\n");
            break;
    }
}

int main() {
    char password[MAX_LENGTH + 1];

    printf("Enter your password (max %d characters): ", MAX_LENGTH);
    if (fgets(password, sizeof(password), stdin) == NULL) {
        fprintf(stderr, "Error reading password.\n");
        return 1;
    }

    // Remove newline character from fgets
    password[strcspn(password, "\n")] = 0;

    int strength_code = check_password_strength(password);
    print_strength_message(strength_code);

    return 0;
}