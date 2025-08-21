//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: safe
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
int has_special_character(const char *password);
void check_password_strength(const char *password);

int main() {
    char password[100];

    printf("Enter a password to check its strength: ");
    fgets(password, sizeof(password), stdin);
    // Remove the newline character from the input, if present
    password[strcspn(password, "\n")] = 0;

    check_password_strength(password);
    return 0;
}

int is_valid_length(const char *password) {
    size_t length = strlen(password);
    return length >= MIN_LENGTH && length <= MAX_LENGTH;
}

int has_uppercase(const char *password) {
    while (*password) {
        if (isupper((unsigned char)*password))
            return 1;
        password++;
    }
    return 0;
}

int has_lowercase(const char *password) {
    while (*password) {
        if (islower((unsigned char)*password))
            return 1;
        password++;
    }
    return 0;
}

int has_digit(const char *password) {
    while (*password) {
        if (isdigit((unsigned char)*password))
            return 1;
        password++;
    }
    return 0;
}

int has_special_character(const char *password) {
    const char *special_characters = "!@#$%^&*()_+-=[]{}|;:',.<>?/`~";
    while (*password) {
        if (strchr(special_characters, *password))
            return 1;
        password++;
    }
    return 0;
}

void check_password_strength(const char *password) {
    if (!is_valid_length(password)) {
        printf("Password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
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
    
    if (!has_special_character(password)) {
        printf("Password must contain at least one special character.\n");
    }

    // Check if all requirements are met
    if (has_uppercase(password) && has_lowercase(password) && has_digit(password) && has_special_character(password)) {
        printf("Password is strong!\n");
    } else {
        printf("Password is weak. Please make it stronger.\n");
    }
}