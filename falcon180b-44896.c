//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: expert-level
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 64

int is_digit(char c) {
    return (c >= '0' && c <= '9');
}

int is_upper(char c) {
    return (c >= 'A' && c <= 'Z');
}

int is_lower(char c) {
    return (c >= 'a' && c <= 'z');
}

int is_special(char c) {
    return (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*' || c == '(' || c == ')' || c == '-' || c == '+' || c == '=' || c == '{' || c == '}' || c == '[' || c == ']' || c == '|' || c == ';' || c == ':' || c == '"' || c == '\'' || c == ',');
}

int is_password_valid(char *password) {
    int length = strlen(password);
    int has_digit = 0;
    int has_upper = 0;
    int has_lower = 0;
    int has_special = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);

        if (is_digit(c)) {
            has_digit = 1;
        } else if (is_upper(c)) {
            has_upper = 1;
        } else if (is_lower(c)) {
            has_lower = 1;
        } else if (is_special(c)) {
            has_special = 1;
        }
    }

    return (length >= 8 && has_digit && has_upper && has_lower && has_special);
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    if (is_password_valid(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}