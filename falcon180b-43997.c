//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: curious
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define LENGTH 100

bool isPasswordValid(char *password) {
    int length = strlen(password);
    if (length < 8) {
        return false;
    }
    bool hasUpperCase = false;
    bool hasLowerCase = false;
    bool hasDigit = false;
    bool hasSpecialChar = false;
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUpperCase = true;
        }
        else if (islower(password[i])) {
            hasLowerCase = true;
        }
        else if (isdigit(password[i])) {
            hasDigit = true;
        }
        else {
            hasSpecialChar = true;
        }
    }
    if (!hasUpperCase) {
        return false;
    }
    if (!hasLowerCase) {
        return false;
    }
    if (!hasDigit) {
        return false;
    }
    if (!hasSpecialChar) {
        return false;
    }
    return true;
}

int main() {
    char password[LENGTH];
    printf("Enter password: ");
    fgets(password, LENGTH, stdin);
    if (isPasswordValid(password)) {
        printf("Password is valid.\n");
    }
    else {
        printf("Password is not valid.\n");
    }
    return 0;
}