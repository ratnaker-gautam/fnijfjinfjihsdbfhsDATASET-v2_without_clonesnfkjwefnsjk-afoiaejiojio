//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 20
#define MIN_LOWER_CASE_CHARS 1
#define MIN_UPPER_CASE_CHARS 1
#define MIN_NUMERICAL_CHARS 1
#define MIN_SPECIAL_CHARS 1

int is_lower_case(char c) {
    return (c >= 'a' && c <= 'z');
}

int is_upper_case(char c) {
    return (c >= 'A' && c <= 'Z');
}

int is_numerical(char c) {
    return (c >= '0' && c <= '9');
}

int is_special_char(char c) {
    return (!is_lower_case(c) &&!is_upper_case(c) &&!is_numerical(c));
}

int is_password_strong(char *password) {
    int length = strlen(password);
    int lower_case_count = 0;
    int upper_case_count = 0;
    int numerical_count = 0;
    int special_count = 0;

    if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
        return 0;
    }

    for (int i = 0; i < length; i++) {
        if (is_lower_case(password[i])) {
            lower_case_count++;
        } else if (is_upper_case(password[i])) {
            upper_case_count++;
        } else if (is_numerical(password[i])) {
            numerical_count++;
        } else {
            special_count++;
        }
    }

    if (lower_case_count < MIN_LOWER_CASE_CHARS ||
        upper_case_count < MIN_UPPER_CASE_CHARS ||
        numerical_count < MIN_NUMERICAL_CHARS ||
        special_count < MIN_SPECIAL_CHARS) {
        return 0;
    }

    return 1;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    if (is_password_strong(password)) {
        printf("Your password is strong!\n");
    } else {
        printf("Your password is weak.\n");
    }

    return 0;
}