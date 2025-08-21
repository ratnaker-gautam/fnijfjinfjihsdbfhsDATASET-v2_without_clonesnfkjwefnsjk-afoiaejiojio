//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: portable
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 100

int is_valid_password(char *password);

int main(void) {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    if (is_valid_password(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}

int is_valid_password(char *password) {
    int length = strlen(password);
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special = 0;

    if (length < 8) {
        return 0;
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_number = 1;
        } else if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '&' || password[i] == '*') {
            has_special = 1;
        }
    }

    if (has_uppercase && has_lowercase && has_number && has_special) {
        return 1;
    }

    return 0;
}