//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>

#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 20

bool isPasswordValid(char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int i;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    if (isPasswordValid(password)) {
        printf("Password is strong\n");
    } else {
        printf("Password is weak\n");
    }

    return 0;
}

bool isPasswordValid(char *password) {
    int length = strlen(password);

    if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
        return false;
    }

    int hasDigit = false;
    int hasUpperCase = false;
    int hasLowerCase = false;

    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            hasDigit = true;
        } else if (isupper(password[i])) {
            hasUpperCase = true;
        } else if (islower(password[i])) {
            hasLowerCase = true;
        }
    }

    if (!hasDigit ||!hasUpperCase ||!hasLowerCase) {
        return false;
    }

    return true;
}