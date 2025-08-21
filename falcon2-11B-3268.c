//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 16
#define MIN_NUM_OF_ALPHA 2
#define MIN_NUM_OF_SYMBOLS 2
#define MIN_NUM_OF_DIGITS 2

int is_alpha(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

int is_digit(char c) {
    return (c >= '0' && c <= '9');
}

int is_symbol(char c) {
    return (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' ||
            c == '^' || c == '&' || c == '*' || c == '(' || c == ')' ||
            c == '-' || c == '_' || c == '+' || c == '=' || c == '{' ||
            c == '}' || c == '|' || c == ';' || c == ':');
}

int main() {
    char password[17];
    int length, alpha_count, digit_count, symbol_count;

    printf("Enter a password (max 16 characters): ");
    fgets(password, 16, stdin);

    // Check if password is empty
    if (strlen(password) == 0) {
        printf("Password cannot be empty.\n");
        return 0;
    }

    // Check if password is too long
    if (strlen(password) > 16) {
        printf("Password cannot be more than 16 characters long.\n");
        return 0;
    }

    // Check if password is too short
    if (strlen(password) < MIN_LENGTH) {
        printf("Password must be at least %d characters long.\n", MIN_LENGTH);
        return 0;
    }

    // Check if password contains only letters
    if (!is_alpha(password[0]) &&!is_alpha(password[strlen(password) - 1])) {
        printf("Password must start and end with a letter.\n");
        return 0;
    }

    // Check if password contains at least one digit
    if (strchr(password, '0') == NULL && strchr(password, '1') == NULL &&
        strchr(password, '2') == NULL && strchr(password, '3') == NULL &&
        strchr(password, '4') == NULL && strchr(password, '5') == NULL &&
        strchr(password, '6') == NULL && strchr(password, '7') == NULL &&
        strchr(password, '8') == NULL && strchr(password, '9') == NULL) {
        printf("Password must contain at least one digit.\n");
        return 0;
    }

    // Check if password contains at least one symbol
    if (strchr(password, '!') == NULL && strchr(password, '@') == NULL &&
        strchr(password, '#') == NULL && strchr(password, '$') == NULL &&
        strchr(password, '%') == NULL && strchr(password, '^') == NULL &&
        strchr(password, '&') == NULL && strchr(password, '*') == NULL &&
        strchr(password, '(') == NULL && strchr(password, ')') == NULL &&
        strchr(password, '-') == NULL && strchr(password, '_') == NULL &&
        strchr(password, '+') == NULL && strchr(password, '=') == NULL &&
        strchr(password, '{') == NULL && strchr(password, '}') == NULL &&
        strchr(password, '|') == NULL && strchr(password, ';') == NULL &&
        strchr(password, ':') == NULL) {
        printf("Password must contain at least one symbol.\n");
        return 0;
    }

    // Check if password contains at least one of each type of character
    alpha_count = 0;
    digit_count = 0;
    symbol_count = 0;

    for (int i = 0; i < strlen(password); i++) {
        if (is_alpha(password[i])) {
            alpha_count++;
        } else if (is_digit(password[i])) {
            digit_count++;
        } else if (is_symbol(password[i])) {
            symbol_count++;
        }
    }

    if (alpha_count < MIN_NUM_OF_ALPHA || digit_count < MIN_NUM_OF_DIGITS ||
        symbol_count < MIN_NUM_OF_SYMBOLS) {
        printf("Password must contain at least %d letters, %d digits, and %d symbols.\n",
                MIN_NUM_OF_ALPHA, MIN_NUM_OF_DIGITS, MIN_NUM_OF_SYMBOLS);
        return 0;
    }

    // Password is strong
    printf("Password is strong.\n");

    return 0;
}