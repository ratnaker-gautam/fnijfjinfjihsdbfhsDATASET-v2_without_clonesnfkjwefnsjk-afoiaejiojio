//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    if (length < 8) {
        printf("Password must be at least 8 characters long.\n");
        return 1;
    }

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special = 0;

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '^' || password[i] == '&' || password[i] == '*') {
            has_special = 1;
        }
    }

    if (!has_uppercase ||!has_lowercase ||!has_digit ||!has_special) {
        printf("Password must contain at least one uppercase letter, one lowercase letter, one digit, and one special character.\n");
        return 1;
    }

    int consecutive_digits = 0;
    int consecutive_letters = 0;

    for (int i = 0; i < length - 1; i++) {
        if (isdigit(password[i]) && isdigit(password[i + 1])) {
            consecutive_digits++;
        } else if (isalpha(password[i]) && isalpha(password[i + 1])) {
            consecutive_letters++;
        }
    }

    if (consecutive_digits > 2 || consecutive_letters > 2) {
        printf("Password must not contain more than two consecutive digits or letters.\n");
        return 1;
    }

    printf("Password is strong.\n");
    return 0;
}