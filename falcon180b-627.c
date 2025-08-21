//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: future-proof
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define PASSWORD_LENGTH_MIN 8
#define PASSWORD_LENGTH_MAX 32
#define PASSWORD_INVALID 0
#define PASSWORD_WEAK 1
#define PASSWORD_MEDIUM 2
#define PASSWORD_STRONG 3

int password_strength(char *password);

int main() {
    char password[PASSWORD_LENGTH_MAX];
    int strength;

    printf("Enter a password: ");
    fgets(password, PASSWORD_LENGTH_MAX, stdin);

    strength = password_strength(password);

    switch (strength) {
        case PASSWORD_INVALID:
            printf("Invalid password!\n");
            break;
        case PASSWORD_WEAK:
            printf("Weak password!\n");
            break;
        case PASSWORD_MEDIUM:
            printf("Medium password!\n");
            break;
        case PASSWORD_STRONG:
            printf("Strong password!\n");
            break;
        default:
            printf("Invalid strength!\n");
            break;
    }

    return 0;
}

int password_strength(char *password) {
    int length = strlen(password);

    if (length < PASSWORD_LENGTH_MIN || length > PASSWORD_LENGTH_MAX) {
        return PASSWORD_INVALID;
    }

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);

        if (isalpha(c)) {
            has_lowercase = 1;
        } else if (isdigit(c)) {
            has_digit = 1;
        } else if (isalnum(c)) {
            has_special = 1;
        } else {
            continue;
        }
    }

    if (!has_uppercase) {
        return PASSWORD_WEAK;
    }

    if (!has_lowercase) {
        return PASSWORD_WEAK;
    }

    if (!has_digit) {
        return PASSWORD_WEAK;
    }

    if (!has_special) {
        return PASSWORD_MEDIUM;
    }

    return PASSWORD_STRONG;
}