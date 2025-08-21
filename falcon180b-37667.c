//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define PASSWORD_MIN_LENGTH 8
#define PASSWORD_MAX_LENGTH 32

int is_valid_password(const char* password) {
    int length = strlen(password);

    if (length < PASSWORD_MIN_LENGTH || length > PASSWORD_MAX_LENGTH) {
        printf("Password must be between %d and %d characters long.\n", PASSWORD_MIN_LENGTH, PASSWORD_MAX_LENGTH);
        return 0;
    }

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special = 0;

    for (int i = 0; i < length; i++) {
        char c = password[i];

        if (isupper(c)) {
            has_uppercase = 1;
        } else if (islower(c)) {
            has_lowercase = 1;
        } else if (isdigit(c)) {
            has_digit = 1;
        } else if (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*') {
            has_special = 1;
        }
    }

    if (!has_uppercase) {
        printf("Password must contain at least one uppercase letter.\n");
        return 0;
    }

    if (!has_lowercase) {
        printf("Password must contain at least one lowercase letter.\n");
        return 0;
    }

    if (!has_digit) {
        printf("Password must contain at least one digit.\n");
        return 0;
    }

    if (!has_special) {
        printf("Password must contain at least one special character.\n");
        return 0;
    }

    return 1;
}

int main() {
    char password[PASSWORD_MAX_LENGTH];

    printf("Enter your password: ");
    fgets(password, PASSWORD_MAX_LENGTH, stdin);

    if (is_valid_password(password)) {
        printf("Password is valid.\n");
    }

    return 0;
}