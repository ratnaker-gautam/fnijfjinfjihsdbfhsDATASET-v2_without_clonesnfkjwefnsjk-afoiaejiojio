//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: complete
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 100
#define MIN_PASSWORD_LENGTH 8
#define MIN_LOWER_CASE 1
#define MIN_UPPER_CASE 1
#define MIN_DIGITS 1
#define MIN_SPECIAL_CHARACTERS 1

int is_valid_password(char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int password_length;

    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    password_length = strlen(password);

    if (is_valid_password(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}

int is_valid_password(char *password) {
    int password_length = strlen(password);
    int has_lower_case = 0;
    int has_upper_case = 0;
    int has_digits = 0;
    int has_special_characters = 0;

    if (password_length < MIN_PASSWORD_LENGTH) {
        return 0;
    }

    for (int i = 0; i < password_length; i++) {
        char c = tolower(password[i]);

        if (isalpha(c)) {
            has_lower_case = 1;
        } else if (isupper(c)) {
            has_upper_case = 1;
        } else if (isdigit(c)) {
            has_digits = 1;
        } else if (!isalnum(c)) {
            has_special_characters = 1;
        }
    }

    if (has_lower_case && has_upper_case && has_digits && has_special_characters) {
        return 1;
    } else {
        return 0;
    }
}