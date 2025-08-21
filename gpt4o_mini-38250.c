//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: multivariable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
int has_uppercase(const char *password);
int has_lowercase(const char *password);
int has_digit(const char *password);
int has_special_char(const char *password);
int is_strong_password(const char *password);
void get_password_input(char *password, size_t size);

int main() {
    const size_t MAX_PASSWORD_LENGTH = 128;
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to Password Strength Checker!\n");
    printf("Please enter your password: ");
    
    get_password_input(password, MAX_PASSWORD_LENGTH);
    
    if (is_strong_password(password)) {
        printf("Your password is strong!\n");
    } else {
        printf("Your password is weak. Please use a stronger password.\n");
    }

    return 0;
}

void get_password_input(char *password, size_t size) {
    fgets(password, size, stdin);
    password[strcspn(password, "\n")] = '\0'; // Remove trailing newline character
}

int has_uppercase(const char *password) {
    while (*password) {
        if (isupper((unsigned char) *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int has_lowercase(const char *password) {
    while (*password) {
        if (islower((unsigned char) *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int has_digit(const char *password) {
    while (*password) {
        if (isdigit((unsigned char) *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int has_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()_+-=[]{}|;':\",.<>?/";
    while (*password) {
        if (strchr(special_chars, *password)) {
            return 1;
        }
        password++;
    }
    return 0;
}

int is_strong_password(const char *password) {
    size_t length = strlen(password);
    if (length < 8) {
        printf("Password must be at least 8 characters long.\n");
        return 0;
    }
    if (!has_uppercase(password)) {
        printf("Password must contain at least one uppercase letter.\n");
        return 0;
    }
    if (!has_lowercase(password)) {
        printf("Password must contain at least one lowercase letter.\n");
        return 0;
    }
    if (!has_digit(password)) {
        printf("Password must contain at least one digit.\n");
        return 0;
    }
    if (!has_special_char(password)) {
        printf("Password must contain at least one special character.\n");
        return 0;
    }
    return 1;
}