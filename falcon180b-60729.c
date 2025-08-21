//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 64

int main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    int length = strlen(password);
    int uppercase = 0, lowercase = 0, numbers = 0, symbols = 0;

    for (int i = 0; i < length; i++) {
        char c = password[i];

        if (c >= 'A' && c <= 'Z') {
            uppercase = 1;
        } else if (c >= 'a' && c <= 'z') {
            lowercase = 1;
        } else if (c >= '0' && c <= '9') {
            numbers = 1;
        } else if (c == '@' || c == '#' || c == '$' || c == '%' || c == '&' || c == '*' || c == '?' || c == '!') {
            symbols = 1;
        }
    }

    int score = 0;

    if (length >= 8) {
        score += 1;
    }

    if (uppercase && lowercase) {
        score += 1;
    } else if (uppercase || lowercase) {
        score += 1;
    }

    if (numbers && symbols) {
        score += 1;
    } else if (numbers || symbols) {
        score += 1;
    }

    if (score >= 3) {
        printf("Your password is strong.\n");
    } else {
        printf("Your password is weak.\n");
    }

    return 0;
}