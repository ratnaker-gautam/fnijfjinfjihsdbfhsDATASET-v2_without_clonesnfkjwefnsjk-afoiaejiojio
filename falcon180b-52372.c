//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: automated
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <math.h>

#define MAX_PASSWORD_LENGTH 50
#define MIN_PASSWORD_LENGTH 8
#define MIN_UPPERCASE_COUNT 1
#define MIN_LOWERCASE_COUNT 1
#define MIN_NUMERIC_COUNT 1
#define MIN_SPECIAL_COUNT 1

int is_uppercase(char c) {
    return (c >= 'A' && c <= 'Z');
}

int is_lowercase(char c) {
    return (c >= 'a' && c <= 'z');
}

int is_numeric(char c) {
    return (c >= '0' && c <= '9');
}

int is_special(char c) {
    return (c >= '!' && c <= '@') || (c >= '#' && c <= '$') || (c >= '%' && c <= '^') || (c >= '&' && c <= '*') || (c >= '(' && c <= ')') || (c >= '-' && c <= '+');
}

int is_valid_password(char *password) {
    int length = strlen(password);
    int uppercase_count = 0;
    int lowercase_count = 0;
    int numeric_count = 0;
    int special_count = 0;

    for (int i = 0; i < length; i++) {
        if (is_uppercase(password[i])) {
            uppercase_count++;
        } else if (is_lowercase(password[i])) {
            lowercase_count++;
        } else if (is_numeric(password[i])) {
            numeric_count++;
        } else if (is_special(password[i])) {
            special_count++;
        }
    }

    return (length >= MIN_PASSWORD_LENGTH && uppercase_count >= MIN_UPPERCASE_COUNT && lowercase_count >= MIN_LOWERCASE_COUNT && numeric_count >= MIN_NUMERIC_COUNT && special_count >= MIN_SPECIAL_COUNT);
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;
    int valid_password = 0;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    if (is_valid_password(password)) {
        valid_password = 1;
        printf("Password is strong\n");
    } else {
        printf("Password is weak\n");
    }

    return 0;
}