//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: interoperable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100
#define MIN_PASSWORD_LENGTH 8
#define MIN_LOWER_CASE_CHARS 1
#define MIN_UPPER_CASE_CHARS 1
#define MIN_NUMERIC_CHARS 1
#define MIN_SPECIAL_CHARS 1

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

int is_valid_password(char *password) {
    int length = strlen(password);
    if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
        return 0;
    }
    int lower_case_count = 0;
    int upper_case_count = 0;
    int numeric_count = 0;
    int special_count = 0;
    for (int i = 0; i < length; i++) {
        char c = password[i];
        if (is_lower_case(c)) {
            lower_case_count++;
        } else if (is_upper_case(c)) {
            upper_case_count++;
        } else if (is_numeric(c)) {
            numeric_count++;
        } else {
            special_count++;
        }
    }
    if (lower_case_count < MIN_LOWER_CASE_CHARS ||
        upper_case_count < MIN_UPPER_CASE_CHARS ||
        numeric_count < MIN_NUMERIC_CHARS ||
        special_count < MIN_SPECIAL_CHARS) {
        return 0;
    }
    return 1;
}

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];
    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH + 1, stdin);
    password[strcspn(password, "\n")] = '\0';
    if (is_valid_password(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }
    return 0;
}