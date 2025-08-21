//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 32

int isValidPassword(char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    if (isValidPassword(password)) {
        printf("Password is strong!\n");
    } else {
        printf("Password is weak!\n");
    }

    return 0;
}

int isValidPassword(char *password) {
    int hasUppercase = 0, hasLowercase = 0, hasDigit = 0, hasSpecialChar = 0;
    int length = strlen(password);

    if (length < 8) {
        return 0;
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUppercase = 1;
        } else if (islower(password[i])) {
            hasLowercase = 1;
        } else if (isdigit(password[i])) {
            hasDigit = 1;
        } else if (password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '^' || password[i] == '&' || password[i] == '*' || password[i] == '!' || password[i] == '?') {
            hasSpecialChar = 1;
        }
    }

    if (hasUppercase && hasLowercase && hasDigit && hasSpecialChar) {
        return 1;
    } else {
        return 0;
    }
}