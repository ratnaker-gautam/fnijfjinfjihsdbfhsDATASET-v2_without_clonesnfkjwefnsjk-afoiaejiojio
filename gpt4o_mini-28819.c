//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function prototypes
int is_valid_length(const char *password);
int has_uppercase(const char *password);
int has_lowercase(const char *password);
int has_digit(const char *password);
int has_special_char(const char *password);
void check_password_strength(const char *password);

int main() {
    char password[256];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from fgets input
    password[strcspn(password, "\n")] = 0; 

    check_password_strength(password);
    
    return 0;
}

int is_valid_length(const char *password) {
    size_t len = strlen(password);
    return len >= MIN_LENGTH && len <= MAX_LENGTH;
}

int has_uppercase(const char *password) {
    while (*password) {
        if (isupper((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int has_lowercase(const char *password) {
    while (*password) {
        if (islower((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int has_digit(const char *password) {
    while (*password) {
        if (isdigit((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int has_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[{]}\\|;:'\",<.>/?`~";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

void check_password_strength(const char *password) {
    if (!is_valid_length(password)) {
        printf("Password length must be between %d and %d characters.\n", MIN_LENGTH, MAX_LENGTH);
        return;
    }

    int strength_score = 0;

    if (has_uppercase(password)) {
        strength_score++;
    }
    if (has_lowercase(password)) {
        strength_score++;
    }
    if (has_digit(password)) {
        strength_score++;
    }
    if (has_special_char(password)) {
        strength_score++;
    }

    switch (strength_score) {
        case 0:
        case 1:
            printf("Your password is weak.\n");
            break;
        case 2:
            printf("Your password is moderate.\n");
            break;
        case 3:
            printf("Your password is strong.\n");
            break;
        case 4:
            printf("Your password is very strong!\n");
            break;
        default:
            printf("Unexpected score, something went wrong!\n");
            break;
    }
}