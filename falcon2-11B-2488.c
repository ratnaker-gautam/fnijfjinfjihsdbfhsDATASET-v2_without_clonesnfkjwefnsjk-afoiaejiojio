//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: multivariable
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

bool is_lowercase(char c) {
    return (c >= 'a' && c <= 'z');
}

bool is_uppercase(char c) {
    return (c >= 'A' && c <= 'Z');
}

bool is_digit(char c) {
    return (c >= '0' && c <= '9');
}

bool is_punctuation(char c) {
    return (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '&' || c == '*' || c == '(' || c == ')' || c == '{' || c == '}' || c == '|' || c == '~');
}

bool is_special_char(char c) {
    return is_punctuation(c) || is_digit(c) || is_lowercase(c) || is_uppercase(c);
}

int main() {
    char password[100];
    int i, length = 0;

    printf("Enter your password: ");
    fgets(password, 100, stdin);
    password[strcspn(password, "\n")] = '\0';

    for (i = 0; password[i]!= '\0'; i++) {
        if (is_lowercase(password[i])) {
            length++;
        }
        else if (is_uppercase(password[i])) {
            length++;
        }
        else if (is_digit(password[i])) {
            length++;
        }
        else if (is_punctuation(password[i])) {
            length++;
        }
        else if (is_special_char(password[i])) {
            length++;
        }
        else {
            length = 0;
            break;
        }
    }

    if (length >= 1 && length <= 8) {
        printf("Password strength: Weak\n");
    }
    else if (length >= 9 && length <= 14) {
        printf("Password strength: Moderate\n");
    }
    else if (length >= 15) {
        printf("Password strength: Strong\n");
    }
    else {
        printf("Password strength: Very Strong\n");
    }

    return 0;
}