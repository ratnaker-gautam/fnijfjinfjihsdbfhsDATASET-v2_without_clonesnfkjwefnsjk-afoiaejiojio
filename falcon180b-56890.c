//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: single-threaded
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;
    int uppercase = 0;
    int lowercase = 0;
    int digit = 0;
    int special = 0;
    int weak = 0;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    if (length < 8) {
        printf("Password is too short.\n");
        weak = 1;
    }

    if (length > 20) {
        printf("Password is too long.\n");
        weak = 1;
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase = 1;
        } else if (islower(password[i])) {
            lowercase = 1;
        } else if (isdigit(password[i])) {
            digit = 1;
        } else if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '&' || password[i] == '*') {
            special = 1;
        }
    }

    if (!uppercase ||!lowercase ||!digit ||!special) {
        printf("Password must contain at least one uppercase letter, one lowercase letter, one digit, and one special character.\n");
        weak = 1;
    }

    if (weak) {
        printf("Password is weak.\n");
    } else {
        printf("Password is strong.\n");
    }

    return 0;
}