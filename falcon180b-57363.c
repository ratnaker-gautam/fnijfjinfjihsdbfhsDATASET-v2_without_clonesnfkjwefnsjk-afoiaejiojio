//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: lively
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 50

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length, i, lowercase = 0, uppercase = 0, digit = 0, special = 0;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    length = strlen(password);

    for (i = 0; i < length; i++) {
        if (isalpha(password[i])) {
            if (islower(password[i])) {
                lowercase = 1;
            }
            else if (isupper(password[i])) {
                uppercase = 1;
            }
        }
        else if (isdigit(password[i])) {
            digit = 1;
        }
        else if (isalnum(password[i]) == 0) {
            special = 1;
        }
    }

    if (length < 8) {
        printf("Password must be at least 8 characters long.\n");
    }
    else if (lowercase == 0 && uppercase == 0) {
        printf("Password must contain at least one uppercase and one lowercase letter.\n");
    }
    else if (digit == 0) {
        printf("Password must contain at least one digit.\n");
    }
    else if (special == 0) {
        printf("Password must contain at least one special character.\n");
    }
    else {
        printf("Password is strong!\n");
    }

    return 0;
}