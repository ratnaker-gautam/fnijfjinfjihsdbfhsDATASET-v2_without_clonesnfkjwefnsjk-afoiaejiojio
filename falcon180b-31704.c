//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: modular
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100
#define MIN_PASSWORD_LENGTH 8
#define MIN_LOWER_CASE_CHARS 1
#define MIN_UPPER_CASE_CHARS 1
#define MIN_NUMERIC_CHARS 1
#define MIN_SPECIAL_CHARS 1

int is_lower_case(char c);
int is_upper_case(char c);
int is_numeric(char c);
int is_special(char c);

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int password_length;
    int lower_case_count = 0;
    int upper_case_count = 0;
    int numeric_count = 0;
    int special_count = 0;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    password_length = strlen(password);

    if (password_length < MIN_PASSWORD_LENGTH) {
        printf("Password must be at least %d characters long.\n", MIN_PASSWORD_LENGTH);
        return 1;
    }

    if (lower_case_count < MIN_LOWER_CASE_CHARS) {
        printf("Password must contain at least %d lowercase letter(s).\n", MIN_LOWER_CASE_CHARS);
        return 1;
    }

    if (upper_case_count < MIN_UPPER_CASE_CHARS) {
        printf("Password must contain at least %d uppercase letter(s).\n", MIN_UPPER_CASE_CHARS);
        return 1;
    }

    if (numeric_count < MIN_NUMERIC_CHARS) {
        printf("Password must contain at least %d numeric character(s).\n", MIN_NUMERIC_CHARS);
        return 1;
    }

    if (special_count < MIN_SPECIAL_CHARS) {
        printf("Password must contain at least %d special character(s).\n", MIN_SPECIAL_CHARS);
        return 1;
    }

    printf("Password is strong.\n");
    return 0;
}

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
    return (!is_lower_case(c) &&!is_upper_case(c) &&!is_numeric(c));
}