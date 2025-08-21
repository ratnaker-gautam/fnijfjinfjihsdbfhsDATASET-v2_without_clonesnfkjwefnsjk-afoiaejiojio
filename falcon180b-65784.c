//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORD_LEN 1024

int is_alphanumeric(char c) {
    return isalnum(c) || c == '!'|| c == '@' || c == '#' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*';
}

int is_special_char(char c) {
    return is_alphanumeric(c) &&!isalnum(c);
}

int is_lowercase(char c) {
    return islower(c);
}

int is_uppercase(char c) {
    return isupper(c);
}

int is_digit(char c) {
    return isdigit(c);
}

int is_password_strong(char *password) {
    int len = strlen(password);
    if (len < 8) {
        return 0;
    }
    int has_lowercase = 0;
    int has_uppercase = 0;
    int has_digit = 0;
    int has_special_char = 0;
    for (int i = 0; i < len; i++) {
        char c = password[i];
        if (is_lowercase(c)) {
            has_lowercase = 1;
        } else if (is_uppercase(c)) {
            has_uppercase = 1;
        } else if (is_digit(c)) {
            has_digit = 1;
        } else if (is_special_char(c)) {
            has_special_char = 1;
        }
    }
    return (has_lowercase && has_uppercase && has_digit && has_special_char);
}

int main() {
    char password[MAX_PASSWORD_LEN];
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LEN, stdin);
    if (is_password_strong(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }
    return 0;
}