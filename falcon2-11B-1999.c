//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: scientific
#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>

bool isUppercase(char c) {
    return (c >= 'A' && c <= 'Z');
}

bool isLowercase(char c) {
    return (c >= 'a' && c <= 'z');
}

bool isDigit(char c) {
    return (c >= '0' && c <= '9');
}

bool isSpecialChar(char c) {
    return (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '&' || c == '*' || c == '+' || c == '-' || c == '=' || c == '^' || c == '_' || c == '|' || c == '~' || c == '`' || c == '{' || c == '}' || c == '[' || c == ']' || c == '.' || c == ',' || c == '/' || c == '?');
}

int checkPasswordStrength(char* password, int* passwordStrength) {
    int length = strlen(password);
    int countUppercase = 0;
    int countLowercase = 0;
    int countDigit = 0;
    int countSpecialChar = 0;

    for (int i = 0; i < length; i++) {
        char c = password[i];
        if (isUppercase(c)) {
            countUppercase++;
        }
        if (isLowercase(c)) {
            countLowercase++;
        }
        if (isDigit(c)) {
            countDigit++;
        }
        if (isSpecialChar(c)) {
            countSpecialChar++;
        }
    }

    if (countUppercase > 0 && countLowercase > 0 && countDigit > 0 && countSpecialChar > 0) {
        *passwordStrength = 1;
        return 1;
    } else {
        *passwordStrength = 0;
        return 0;
    }
}

int main() {
    char password[100];
    int passwordStrength = 0;

    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);

    if (checkPasswordStrength(password, &passwordStrength)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}