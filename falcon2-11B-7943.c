//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: real-life
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 16
#define MIN_PASSWORD_LENGTH 8
#define MIN_NUMERIC_CHARACTERS 1
#define MIN_UPPERCASE_CHARACTERS 1
#define MIN_LOWERCASE_CHARACTERS 1

int isUpperCase(char c) {
    return (c >= 'A' && c <= 'Z');
}

int isLowerCase(char c) {
    return (c >= 'a' && c <= 'z');
}

int isNumeric(char c) {
    return (c >= '0' && c <= '9');
}

int checkPasswordStrength(char password[]) {
    int length = strlen(password);
    if (length < MIN_PASSWORD_LENGTH) {
        return 0; // Not strong enough
    }

    int numericCount = 0;
    int upperCaseCount = 0;
    int lowerCaseCount = 0;
    for (int i = 0; i < length; i++) {
        char c = password[i];
        if (isNumeric(c)) {
            numericCount++;
        }
        if (isUpperCase(c)) {
            upperCaseCount++;
        }
        if (isLowerCase(c)) {
            lowerCaseCount++;
        }
    }

    if (numericCount < MIN_NUMERIC_CHARACTERS) {
        return 0; // Not strong enough
    }

    if (upperCaseCount < MIN_UPPERCASE_CHARACTERS) {
        return 0; // Not strong enough
    }

    if (lowerCaseCount < MIN_LOWERCASE_CHARACTERS) {
        return 0; // Not strong enough
    }

    return 1; // Strong enough
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    if (checkPasswordStrength(password)) {
        printf("Password is strong enough.\n");
    } else {
        printf("Password is not strong enough.\n");
    }

    return 0;
}