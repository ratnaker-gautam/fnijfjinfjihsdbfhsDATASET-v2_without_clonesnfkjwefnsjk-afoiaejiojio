//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: minimalist
#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>
#include <string.h>

#define MIN_LENGTH 8

bool is_digit(char c) {
    return '0' <= c && c <= '9';
}

bool has_digit(const char *password, size_t length) {
    for (size_t i = 0; i < length; ++i) {
        if (is_digit(password[i])) {
            return true;
        }
    }
    return false;
}

bool has_uppercase(const char *password, size_t length) {
    for (size_t i = 0; i < length; ++i) {
        if (isupper(password[i])) {
            return true;
        }
    }
    return false;
}

bool has_lowercase(const char *password, size_t length) {
    for (size_t i = 0; i < length; ++i) {
        if (islower(password[i])) {
            return true;
        }
    }
    return false;
}

bool check_password_strength(const char *password, size_t length) {
    return length >= MIN_LENGTH &&
           has_digit(password, length) &&
           has_uppercase(password, length) &&
           has_lowercase(password, length);
}

int main() {
    char password[128];
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);
    size_t length = strlen(password);
    if (length > 0 && password[length - 1] == '\n') {
        password[length - 1] = '\0';
    }

    bool strong_password = check_password_strength(password, length);

    printf(strong_password ? "Strong password\n" : "Weak password\n");
    return 0;
}