//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: inquisitive
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 32
#define MIN_PASSWORD_LENGTH 8
#define MIN_LOWER_CASE_COUNT 1
#define MIN_UPPER_CASE_COUNT 1
#define MIN_NUMERIC_COUNT 1
#define MIN_SPECIAL_COUNT 1

int is_lower_case(char c) {
    return (c >= 'a' && c <= 'z');
}

int is_upper_case(char c) {
    return (c >= 'A' && c <= 'Z');
}

int is_numeric(char c) {
    return (c >= '0' && c <= '9');
}

int is_special(char c) {
    return (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*');
}

int is_password_valid(char *password) {
    int lower_case_count = 0;
    int upper_case_count = 0;
    int numeric_count = 0;
    int special_count = 0;
    int length = strlen(password);

    if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
        return 0;
    }

    for (int i = 0; i < length; i++) {
        if (is_lower_case(password[i])) {
            lower_case_count++;
        } else if (is_upper_case(password[i])) {
            upper_case_count++;
        } else if (is_numeric(password[i])) {
            numeric_count++;
        } else if (is_special(password[i])) {
            special_count++;
        }
    }

    if (lower_case_count < MIN_LOWER_CASE_COUNT ||
        upper_case_count < MIN_UPPER_CASE_COUNT ||
        numeric_count < MIN_NUMERIC_COUNT ||
        special_count < MIN_SPECIAL_COUNT) {
        return 0;
    }

    return 1;
}

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH + 1, stdin);

    if (is_password_valid(password)) {
        printf("Password is strong!\n");
    } else {
        printf("Password is weak!\n");
    }

    return 0;
}