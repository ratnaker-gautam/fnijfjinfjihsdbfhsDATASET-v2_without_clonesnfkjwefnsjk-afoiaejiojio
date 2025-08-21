//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: modular
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 100
#define MIN_LENGTH 8

int is_valid_password(char* password);
int is_strong_password(char* password);

int main() {
    char password[MAX_LENGTH];

    printf("Enter password: ");
    fgets(password, MAX_LENGTH, stdin);

    if (is_valid_password(password)) {
        if (is_strong_password(password)) {
            printf("Password is strong.\n");
        } else {
            printf("Password is weak.\n");
        }
    } else {
        printf("Invalid password.\n");
    }

    return 0;
}

int is_valid_password(char* password) {
    int length = strlen(password);

    if (length < MIN_LENGTH) {
        return 0;
    }

    int has_digit = 0;
    int has_upper = 0;
    int has_lower = 0;

    for (int i = 0; i < length; i++) {
        char c = password[i];

        if (isdigit(c)) {
            has_digit = 1;
        } else if (isupper(c)) {
            has_upper = 1;
        } else if (islower(c)) {
            has_lower = 1;
        }
    }

    if (!has_digit ||!has_upper ||!has_lower) {
        return 0;
    }

    return 1;
}

int is_strong_password(char* password) {
    int length = strlen(password);
    int has_digit = 0;
    int has_upper = 0;
    int has_lower = 0;
    int has_special = 0;

    for (int i = 0; i < length; i++) {
        char c = password[i];

        if (isdigit(c)) {
            has_digit = 1;
        } else if (isupper(c)) {
            has_upper = 1;
        } else if (islower(c)) {
            has_lower = 1;
        } else if (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '&' || c == '*' || c == '?') {
            has_special = 1;
        }
    }

    if (!has_digit ||!has_upper ||!has_lower ||!has_special) {
        return 0;
    }

    return 1;
}