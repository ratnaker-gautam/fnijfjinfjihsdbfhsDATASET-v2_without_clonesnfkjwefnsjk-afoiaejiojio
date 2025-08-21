//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 64

int is_digit(char c) {
    return (c >= '0' && c <= '9');
}

int is_lowercase(char c) {
    return (c >= 'a' && c <= 'z');
}

int is_uppercase(char c) {
    return (c >= 'A' && c <= 'Z');
}

int is_special(char c) {
    return (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*' || c == '?');
}

int is_valid_password(char *password) {
    int length = strlen(password);

    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        return 0;
    }

    int has_digit = 0;
    int has_lowercase = 0;
    int has_uppercase = 0;
    int has_special = 0;

    for (int i = 0; i < length; i++) {
        if (is_digit(password[i])) {
            has_digit = 1;
        } else if (is_lowercase(password[i])) {
            has_lowercase = 1;
        } else if (is_uppercase(password[i])) {
            has_uppercase = 1;
        } else if (is_special(password[i])) {
            has_special = 1;
        }
    }

    if (!has_digit ||!has_lowercase ||!has_uppercase ||!has_special) {
        return 0;
    }

    return 1;
}

int main() {
    char password[MAX_LENGTH + 1];

    printf("Enter password: ");
    fgets(password, MAX_LENGTH + 1, stdin);

    if (is_valid_password(password)) {
        printf("Password is valid.\n");
    } else {
        printf("Password is not valid.\n");
    }

    return 0;
}