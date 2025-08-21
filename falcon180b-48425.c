//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TRUE 1
#define FALSE 0
#define PASSWORD_MAX_LENGTH 64

int is_valid_password(char *password);

int main(void) {
    char password[PASSWORD_MAX_LENGTH];

    printf("Enter a password to check its strength: ");
    fgets(password, PASSWORD_MAX_LENGTH, stdin);

    if (is_valid_password(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}

int is_valid_password(char *password) {
    int has_uppercase = FALSE;
    int has_lowercase = FALSE;
    int has_digit = FALSE;
    int has_special = FALSE;
    int length = strlen(password);

    if (length < 8) {
        return FALSE;
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = TRUE;
        } else if (islower(password[i])) {
            has_lowercase = TRUE;
        } else if (isdigit(password[i])) {
            has_digit = TRUE;
        } else if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '^' || password[i] == '&' || password[i] == '*') {
            has_special = TRUE;
        }
    }

    if (has_uppercase && has_lowercase && has_digit && has_special) {
        return TRUE;
    } else {
        return FALSE;
    }
}