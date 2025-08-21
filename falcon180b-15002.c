//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: retro
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 100

int is_upper(char c) {
    return (c >= 'A' && c <= 'Z');
}

int is_lower(char c) {
    return (c >= 'a' && c <= 'z');
}

int is_digit(char c) {
    return (c >= '0' && c <= '9');
}

int is_special(char c) {
    return (c >= '!' && c <= '/' && c!= '\\');
}

int is_valid(char c) {
    return is_upper(c) || is_lower(c) || is_digit(c) || is_special(c);
}

int is_strong(char *password) {
    int length = strlen(password);
    int has_upper = 0;
    int has_lower = 0;
    int has_digit = 0;
    int has_special = 0;
    int i;

    for (i = 0; i < length; i++) {
        if (is_upper(password[i])) {
            has_upper = 1;
        } else if (is_lower(password[i])) {
            has_lower = 1;
        } else if (is_digit(password[i])) {
            has_digit = 1;
        } else if (is_special(password[i])) {
            has_special = 1;
        }
    }

    return (length >= 8 && has_upper && has_lower && has_digit && has_special);
}

int main() {
    char password[MAX_LENGTH];
    int length;

    printf("Enter your password: ");
    fgets(password, MAX_LENGTH, stdin);
    length = strlen(password);

    if (is_strong(password)) {
        printf("Your password is strong!\n");
    } else {
        printf("Your password is weak!\n");
    }

    return 0;
}