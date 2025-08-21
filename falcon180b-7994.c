//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: imaginative
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 100
#define MIN_PASSWORD_LENGTH 8
#define MIN_UPPERCASE_CHARS 1
#define MIN_LOWERCASE_CHARS 1
#define MIN_NUMERIC_CHARS 1
#define MIN_SPECIAL_CHARS 1

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length = 0;
    int uppercase_count = 0;
    int lowercase_count = 0;
    int numeric_count = 0;
    int special_count = 0;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    if (length < MIN_PASSWORD_LENGTH) {
        printf("Password must be at least %d characters long.\n", MIN_PASSWORD_LENGTH);
        return 1;
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase_count++;
        } else if (islower(password[i])) {
            lowercase_count++;
        } else if (isdigit(password[i])) {
            numeric_count++;
        } else if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '&' || password[i] == '*' || password[i] == '?') {
            special_count++;
        }
    }

    if (uppercase_count < MIN_UPPERCASE_CHARS) {
        printf("Password must contain at least %d uppercase character(s).\n", MIN_UPPERCASE_CHARS);
        return 1;
    }

    if (lowercase_count < MIN_LOWERCASE_CHARS) {
        printf("Password must contain at least %d lowercase character(s).\n", MIN_LOWERCASE_CHARS);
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