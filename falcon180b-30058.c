//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100
#define MIN_PASSWORD_LENGTH 8

int is_password_valid(char *password);
int is_password_strong(char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int password_length;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    password_length = strlen(password);

    if (password_length < MIN_PASSWORD_LENGTH) {
        printf("Password must be at least %d characters long.\n", MIN_PASSWORD_LENGTH);
        return 1;
    }

    if (!is_password_valid(password)) {
        printf("Password is not valid.\n");
        return 1;
    }

    if (is_password_strong(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}

int is_password_valid(char *password) {
    int i;

    for (i = 0; i < strlen(password); i++) {
        if (!isalnum(password[i])) {
            return 0;
        }
    }

    return 1;
}

int is_password_strong(char *password) {
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special_char = 0;
    int i;

    for (i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else {
            has_special_char = 1;
        }
    }

    if (has_uppercase && has_lowercase && has_digit && has_special_char) {
        return 1;
    } else {
        return 0;
    }
}