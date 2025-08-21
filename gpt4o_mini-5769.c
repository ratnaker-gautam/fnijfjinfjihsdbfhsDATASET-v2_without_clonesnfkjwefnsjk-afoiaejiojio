//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: light-weight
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

int has_special_character(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/`~";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int is_valid_length(const char *password) {
    int length = strlen(password);
    return length >= MIN_LENGTH && length <= MAX_LENGTH;
}

void check_password_strength(const char *password) {
    if (!is_valid_length(password)) {
        printf("Password must be between %d and %d characters.\n", MIN_LENGTH, MAX_LENGTH);
        return;
    }

    int strength_score = 0;

    if (has_uppercase(password)) strength_score++;
    if (has_lowercase(password)) strength_score++;
    if (has_digit(password)) strength_score++;
    if (has_special_character(password)) strength_score++;
    
    printf("Password Strength: ");
    switch (strength_score) {
        case 0:
        case 1:
            printf("Very Weak\n");
            break;
        case 2:
            printf("Weak\n");
            break;
        case 3:
            printf("Medium\n");
            break;
        case 4:
            printf("Strong\n");
            break;
        default:
            printf("Error in scoring\n");
            break;
    }
}

int main() {
    char password[256];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password: ");
    if (fgets(password, sizeof(password), stdin) != NULL) {
        password[strcspn(password, "\n")] = 0; // Remove newline character
        check_password_strength(password);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}