//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 64
#define LOWERCASE_CHARACTERS "abcdefghijklmnopqrstuvwxyz"
#define UPPERCASE_CHARACTERS "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define NUMERIC_CHARACTERS "0123456789"
#define SPECIAL_CHARACTERS "!@#$%^&*()-_+=[]{}\\|;:,.<>?/~"

bool contains_uppercase(char *password) {
    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            return true;
        }
    }
    return false;
}

bool contains_lowercase(char *password) {
    for (int i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            return true;
        }
    }
    return false;
}

bool contains_numeric(char *password) {
    for (int i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            return true;
        }
    }
    return false;
}

bool contains_special(char *password) {
    for (int i = 0; i < strlen(password); i++) {
        for (int j = 0; j < strlen(SPECIAL_CHARACTERS); j++) {
            if (password[i] == SPECIAL_CHARACTERS[j]) {
                return true;
            }
        }
    }
    return false;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    password[strcspn(password, "\n")] = '\0';

    int length = strlen(password);
    if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
        printf("Password must be between %d and %d characters long.\n", MIN_PASSWORD_LENGTH, MAX_PASSWORD_LENGTH);
        return 1;
    }

    if (!contains_uppercase(password)) {
        printf("Password must contain at least one uppercase letter.\n");
        return 1;
    }

    if (!contains_lowercase(password)) {
        printf("Password must contain at least one lowercase letter.\n");
        return 1;
    }

    if (!contains_numeric(password)) {
        printf("Password must contain at least one number.\n");
        return 1;
    }

    if (!contains_special(password)) {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    printf("Password is strong!\n");
    return 0;
}