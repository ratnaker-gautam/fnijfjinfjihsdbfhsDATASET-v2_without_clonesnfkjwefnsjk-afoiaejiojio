//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: relaxed
#include <stdio.h>
#include <ctype.h>
#include <string.h>

int is_uppercase(char c) {
    return (c >= 'A' && c <= 'Z');
}

int is_lowercase(char c) {
    return (c >= 'a' && c <= 'z');
}

int is_digit(char c) {
    return (c >= '0' && c <= '9');
}

int is_special(char c) {
    return (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' ||
            c == '&' || c == '*' || c == '(' || c == ')' ||
            c == '^' || c == '{' || c == '}' || c == '|' || c == '}' ||
            c == '~');
}

int is_valid_password(char *password) {
    int min_length = 8;
    int max_length = 20;
    int i;

    if (strlen(password) < min_length || strlen(password) > max_length) {
        return 0;
    }

    for (i = 0; i < strlen(password); i++) {
        if (is_uppercase(password[i]) && is_lowercase(password[i]) &&
            is_digit(password[i]) && is_special(password[i])) {
            return 1;
        }
    }

    return 0;
}

int main() {
    char password[21];

    printf("Enter a password: ");
    fgets(password, 21, stdin);
    password[strcspn(password, "\n")] = '\0';

    if (is_valid_password(password)) {
        printf("Valid password.\n");
    } else {
        printf("Invalid password.\n");
    }

    return 0;
}