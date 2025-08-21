//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: automated
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8

// Function prototypes
int is_valid_length(const char *password);
int contains_uppercase(const char *password);
int contains_lowercase(const char *password);
int contains_digit(const char *password);
int contains_special_char(const char *password);
void check_password_strength(const char *password);

int main() {
    char password[256];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Enter a password to check its strength: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from the input
    password[strcspn(password, "\n")] = 0;

    check_password_strength(password);

    return 0;
}

int is_valid_length(const char *password) {
    return strlen(password) >= MIN_LENGTH;
}

int contains_uppercase(const char *password) {
    while (*password) {
        if (isupper((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int contains_lowercase(const char *password) {
    while (*password) {
        if (islower((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int contains_digit(const char *password) {
    while (*password) {
        if (isdigit((unsigned char)*password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int contains_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-+=<>?/";

    while (*password) {
        if (strchr(special_chars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

void check_password_strength(const char *password) {
    int length_ok = is_valid_length(password);
    int upper_ok = contains_uppercase(password);
    int lower_ok = contains_lowercase(password);
    int digit_ok = contains_digit(password);
    int special_ok = contains_special_char(password);

    printf("Password Strength Assessment:\n");

    if (length_ok && upper_ok && lower_ok && digit_ok && special_ok) {
        printf("Strength: Strong\n");
    } else {
        printf("Strength: Weak\n");

        if (!length_ok) {
            printf("  - Must be at least %d characters long\n", MIN_LENGTH);
        }
        if (!upper_ok) {
            printf("  - Must contain at least one uppercase letter\n");
        }
        if (!lower_ok) {
            printf("  - Must contain at least one lowercase letter\n");
        }
        if (!digit_ok) {
            printf("  - Must contain at least one digit\n");
        }
        if (!special_ok) {
            printf("  - Must contain at least one special character\n");
        }
    }
}