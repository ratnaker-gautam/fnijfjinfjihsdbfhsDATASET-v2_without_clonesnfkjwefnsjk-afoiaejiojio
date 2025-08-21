//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: inquisitive
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

bool is_digit(char c) {
    return (c >= '0' && c <= '9');
}

bool is_lowercase(char c) {
    return (c >= 'a' && c <= 'z');
}

bool is_uppercase(char c) {
    return (c >= 'A' && c <= 'Z');
}

bool is_symbol(char c) {
    return (c >= '!' && c <= '@');
}

bool is_password_strong(char* password) {
    int len = strlen(password);
    bool has_digit = false;
    bool has_lowercase = false;
    bool has_uppercase = false;
    bool has_symbol = false;

    for (int i = 0; i < len; i++) {
        char c = password[i];

        if (is_digit(c)) {
            has_digit = true;
        }

        if (is_lowercase(c)) {
            has_lowercase = true;
        }

        if (is_uppercase(c)) {
            has_uppercase = true;
        }

        if (is_symbol(c)) {
            has_symbol = true;
        }
    }

    return (has_digit && has_lowercase && has_uppercase && has_symbol);
}

int main() {
    char password[20];
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);

    if (is_password_strong(password)) {
        printf("Strong password!\n");
    } else {
        printf("Weak password!\n");
    }

    return 0;
}