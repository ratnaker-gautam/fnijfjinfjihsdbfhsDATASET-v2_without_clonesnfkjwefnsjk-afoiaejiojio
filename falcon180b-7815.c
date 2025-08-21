//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 64

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;

    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
        printf("Password length must be between %d and %d characters.\n", MIN_PASSWORD_LENGTH, MAX_PASSWORD_LENGTH);
        return 1;
    }

    if (!isalpha(password[0])) {
        printf("Password must start with a letter.\n");
        return 1;
    }

    int uppercase = 0, lowercase = 0, digit = 0, special = 0;

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase = 1;
        } else if (islower(password[i])) {
            lowercase = 1;
        } else if (isdigit(password[i])) {
            digit = 1;
        } else if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '&' || password[i] == '*' || password[i] == '?' || password[i] == '^' || password[i] == '~') {
            special = 1;
        }
    }

    if (!uppercase ||!lowercase ||!digit ||!special) {
        printf("Password must contain at least one uppercase letter, one lowercase letter, one digit, and one special character.\n");
        return 1;
    }

    int complexity = 0;
    if (length >= 12) {
        complexity += 1;
    }
    if (length >= 16) {
        complexity += 2;
    }
    if (length >= 20) {
        complexity += 3;
    }
    if (length >= 24) {
        complexity += 4;
    }
    if (length >= 28) {
        complexity += 5;
    }

    printf("Password strength: ");
    for (int i = 0; i < complexity; i++) {
        printf("*");
    }
    printf("\n");

    return 0;
}