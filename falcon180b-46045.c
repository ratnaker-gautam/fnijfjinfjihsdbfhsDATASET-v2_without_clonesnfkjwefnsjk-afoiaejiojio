//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: complete
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 16

int is_alpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

int is_digit(char c) {
    return c >= '0' && c <= '9';
}

int is_special_char(char c) {
    return (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '&' || c == '*' || c == '?');
}

int is_password_valid(char *password) {
    int length = strlen(password);
    if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
        return 0;
    }
    int has_alpha = 0, has_digit = 0, has_special_char = 0;
    for (int i = 0; i < length; i++) {
        if (is_alpha(password[i])) {
            has_alpha = 1;
        } else if (is_digit(password[i])) {
            has_digit = 1;
        } else if (is_special_char(password[i])) {
            has_special_char = 1;
        }
    }
    if (!has_alpha ||!has_digit ||!has_special_char) {
        return 0;
    }
    return 1;
}

void main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    int is_valid = is_password_valid(password);
    if (is_valid) {
        printf("Password is valid.\n");
    } else {
        printf("Password is not valid.\n");
    }
}