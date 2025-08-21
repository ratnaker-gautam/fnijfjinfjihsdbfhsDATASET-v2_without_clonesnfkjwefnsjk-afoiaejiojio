//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: genius
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

bool is_alphabetic(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool is_numeric(char c) {
    return (c >= '0' && c <= '9');
}

bool is_special(char c) {
    return (c == '!') || (c == '@') || (c == '#') || (c == '$') ||
           (c == '%') || (c == '^') || (c == '&') || (c == '*') ||
           (c == '(') || (c == ')') || (c == '_') || (c == '=') ||
           (c == '+') || (c == '-') || (c == ';') || (c == ',') ||
           (c == '.') || (c == '/') || (c == '?') || (c == '[') ||
           (c == ']') || (c == '{') || (c == '}') || (c == '|') ||
           (c == '~');
}

bool is_valid_password(char *password, int length) {
    if (length < 8 || length > 20) {
        return false;
    }

    for (int i = 0; i < length; i++) {
        if (!is_alphabetic(password[i]) &&!is_numeric(password[i]) &&
           !is_special(password[i])) {
            return false;
        }
    }

    return true;
}

int main() {
    char password[21];
    int length = 0;

    printf("Enter your password: ");
    fgets(password, 20, stdin);

    length = strlen(password);

    if (is_valid_password(password, length)) {
        printf("Your password is valid.\n");
    } else {
        printf("Your password is not valid.\n");
    }

    return 0;
}