//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: cheerful
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 16
#define MIN_PASSWORD_LENGTH 6
#define MIN_UPPERCASE_LETTERS 1
#define MIN_LOWERCASE_LETTERS 1
#define MIN_DIGITS 1
#define MIN_SPECIAL_CHARACTERS 1

int isUpperCase(char c) {
    return (c >= 'A' && c <= 'Z');
}

int isLowerCase(char c) {
    return (c >= 'a' && c <= 'z');
}

int isDigit(char c) {
    return (c >= '0' && c <= '9');
}

int isSpecialCharacter(char c) {
    return (c >= '!' && c <= '@') ||
           (c >= '#' && c <= '&') ||
           (c >= '*' && c <= '~');
}

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];
    int passwordLength = 0;
    int upperCaseCount = 0;
    int lowerCaseCount = 0;
    int digitCount = 0;
    int specialCharacterCount = 0;
    int isValidPassword = 0;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    passwordLength = strlen(password);

    if (passwordLength >= MIN_PASSWORD_LENGTH) {
        for (int i = 0; i < passwordLength; i++) {
            char c = password[i];

            if (isUpperCase(c)) {
                upperCaseCount++;
            }

            if (isLowerCase(c)) {
                lowerCaseCount++;
            }

            if (isDigit(c)) {
                digitCount++;
            }

            if (isSpecialCharacter(c)) {
                specialCharacterCount++;
            }
        }

        if (upperCaseCount >= MIN_UPPERCASE_LETTERS &&
                lowerCaseCount >= MIN_LOWERCASE_LETTERS &&
                digitCount >= MIN_DIGITS &&
                specialCharacterCount >= MIN_SPECIAL_CHARACTERS) {
            isValidPassword = 1;
        }
    }

    if (isValidPassword) {
        printf("Your password is strong.\n");
    } else {
        printf("Your password is weak.\n");
    }

    return 0;
}