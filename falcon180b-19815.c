//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: interoperable
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_PASSWORD_LENGTH 100

bool isPasswordValid(char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    if (isPasswordValid(password)) {
        printf("Your password is strong enough.\n");
    } else {
        printf("Your password is weak. Please choose a stronger one.\n");
    }

    return 0;
}

bool isPasswordValid(char *password) {
    int length = strlen(password);

    if (length < 8) {
        return false;
    }

    int hasUppercase = false;
    int hasLowercase = false;
    int hasDigit = false;
    int hasSpecialChar = false;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);

        if (isalpha(c)) {
            if (isupper(c)) {
                hasUppercase = true;
            } else {
                hasLowercase = true;
            }
        } else if (isdigit(c)) {
            hasDigit = true;
        } else {
            hasSpecialChar = true;
        }
    }

    if (!hasUppercase ||!hasLowercase ||!hasDigit ||!hasSpecialChar) {
        return false;
    }

    return true;
}