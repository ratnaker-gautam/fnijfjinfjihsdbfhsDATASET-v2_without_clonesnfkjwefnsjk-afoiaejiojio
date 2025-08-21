//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: active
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
        if (isupper(*password)) return 1;
        password++;
    }
    return 0;
}

int check_lowercase(const char *password) {
    while (*password) {
        if (islower(*password)) return 1;
        password++;
    }
    return 0;
}

int check_digit(const char *password) {
    while (*password) {
        if (isdigit(*password)) return 1;
        password++;
    }
    return 0;
}

int check_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{};:'\"\\|,.<>?/";
    while (*password) {
        if (strchr(special_chars, *password)) return 1;
        password++;
    }
    return 0;
}

int check_consecutive_chars(const char *password) {
    for (int i = 0; i < strlen(password) - 2; i++) {
        if (password[i] == password[i + 1] && password[i] == password[i + 2]) {
            return 1; // Found three consecutive identical characters
        }
    }
    return 0;
}

void password_strength(const char *password) {
    if (!check_length(password)) {
        printf("Password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
        return;
    }
    if (!check_uppercase(password)) {
        printf("Password must contain at least one uppercase letter.\n");
        return;
    }
    if (!check_lowercase(password)) {
        printf("Password must contain at least one lowercase letter.\n");
        return;
    }
    if (!check_digit(password)) {
        printf("Password must contain at least one digit.\n");
        return;
    }
    if (!check_special_char(password)) {
        printf("Password must contain at least one special character.\n");
        return;
    }
    if (check_consecutive_chars(password)) {
        printf("Password must not contain three consecutive identical characters.\n");
        return;
    }
    printf("Password is strong!\n");
}

int main() {
    char password[100];

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove trailing newline character added by fgets
    password[strcspn(password, "\n")] = 0;

    password_strength(password);

    return 0;
}