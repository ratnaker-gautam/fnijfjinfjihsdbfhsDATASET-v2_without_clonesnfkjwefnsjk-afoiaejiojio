//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 32

int check_password_strength(const char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    printf("Password strength: %d\n", check_password_strength(password));
    return 0;
}

int check_password_strength(const char *password) {
    int length = strlen(password);
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special = 0;
    int has_consecutive = 0;

    if (length < 8) {
        return 1;
    }

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            if (isupper(c)) {
                has_uppercase = 1;
            } else {
                has_lowercase = 1;
            }
        } else if (isdigit(c)) {
            has_digit = 1;
        } else {
            has_special = 1;
        }
    }

    for (int i = 0; i < length - 1; i++) {
        if (isdigit(password[i]) && isdigit(password[i + 1])) {
            has_consecutive = 1;
            break;
        }
    }

    int strength = 0;
    if (has_uppercase && has_lowercase && has_digit && has_special) {
        strength = 4;
    } else if (has_uppercase && has_lowercase && has_digit) {
        strength = 3;
    } else if (has_uppercase && has_lowercase) {
        strength = 2;
    } else if (has_uppercase || has_lowercase || has_digit || has_special) {
        strength = 1;
    }

    if (has_consecutive) {
        strength--;
    }

    return strength;
}