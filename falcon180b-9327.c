//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_PASSWORD_LENGTH 32

bool has_uppercase(const char* password) {
    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            return true;
        }
    }
    return false;
}

bool has_lowercase(const char* password) {
    for (int i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            return true;
        }
    }
    return false;
}

bool has_digit(const char* password) {
    for (int i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            return true;
        }
    }
    return false;
}

bool has_special_char(const char* password) {
    for (int i = 0; i < strlen(password); i++) {
        if (!isalnum(password[i])) {
            return true;
        }
    }
    return false;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    if (strlen(password) < 8) {
        printf("Password must be at least 8 characters long.\n");
        return 1;
    }

    if (!has_uppercase(password)) {
        printf("Password must contain at least one uppercase letter.\n");
        return 1;
    }

    if (!has_lowercase(password)) {
        printf("Password must contain at least one lowercase letter.\n");
        return 1;
    }

    if (!has_digit(password)) {
        printf("Password must contain at least one digit.\n");
        return 1;
    }

    if (!has_special_char(password)) {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    printf("Your password is strong.\n");
    return 0;
}