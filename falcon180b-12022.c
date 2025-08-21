//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: protected
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 100

int main() {
    char password[MAX_LENGTH];
    int length = 0;
    int lowercase = 0;
    int uppercase = 0;
    int digit = 0;
    int special = 0;

    printf("Enter your password: ");
    fgets(password, MAX_LENGTH, stdin);
    length = strlen(password);

    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            lowercase = 1;
        }
        else if (isupper(password[i])) {
            uppercase = 1;
        }
        else if (isdigit(password[i])) {
            digit = 1;
        }
        else if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '^' || password[i] == '&' || password[i] == '*') {
            special = 1;
        }
    }

    if (length < 8) {
        printf("Password should be at least 8 characters long.\n");
        return 1;
    }
    else if (!lowercase &&!uppercase &&!digit &&!special) {
        printf("Password should contain at least one lowercase letter, one uppercase letter, one digit, and one special character.\n");
        return 2;
    }
    else if (lowercase && uppercase && digit && special) {
        printf("Password is strong.\n");
    }
    else {
        printf("Password is moderate.\n");
    }

    return 0;
}