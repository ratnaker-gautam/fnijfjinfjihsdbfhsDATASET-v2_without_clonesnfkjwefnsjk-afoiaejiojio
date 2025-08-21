//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 100

int main() {
    char password[MAX_LENGTH];
    int length = 0;
    int uppercase = 0;
    int lowercase = 0;
    int digit = 0;
    int special = 0;

    printf("Enter your password: ");
    fgets(password, MAX_LENGTH, stdin);
    length = strlen(password);

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase = 1;
        } else if (islower(password[i])) {
            lowercase = 1;
        } else if (isdigit(password[i])) {
            digit = 1;
        } else if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '&' || password[i] == '*' || password[i] == '?') {
            special = 1;
        }
    }

    int strength = 0;

    if (length >= 8) {
        strength++;
    }

    if (uppercase) {
        strength++;
    }

    if (lowercase) {
        strength++;
    }

    if (digit) {
        strength++;
    }

    if (special) {
        strength++;
    }

    printf("Password strength: ");

    for (int i = 0; i < strength; i++) {
        printf("*");
    }

    printf("\n");

    return 0;
}