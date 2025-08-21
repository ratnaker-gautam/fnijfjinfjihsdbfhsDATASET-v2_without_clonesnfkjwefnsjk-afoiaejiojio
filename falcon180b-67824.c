//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: authentic
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 32
#define MIN_PASSWORD_LENGTH 8

int checkPasswordStrength(char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    int strength = checkPasswordStrength(password);

    switch (strength) {
        case 1:
            printf("Weak\n");
            break;
        case 2:
            printf("Medium\n");
            break;
        case 3:
            printf("Strong\n");
            break;
        default:
            printf("Invalid\n");
            break;
    }

    return 0;
}

int checkPasswordStrength(char *password) {
    int length = strlen(password);

    if (length < MIN_PASSWORD_LENGTH) {
        return 0;
    }

    int hasUpperCase = 0;
    int hasLowerCase = 0;
    int hasNumber = 0;
    int hasSpecialChar = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);

        if (isalpha(c)) {
            if (isupper(c)) {
                hasUpperCase = 1;
            } else {
                hasLowerCase = 1;
            }
        } else if (isdigit(c)) {
            hasNumber = 1;
        } else if (!isalnum(c)) {
            hasSpecialChar = 1;
        }
    }

    int strength = 0;

    if (hasUpperCase && hasLowerCase && hasNumber && hasSpecialChar) {
        strength = 3;
    } else if (hasUpperCase && hasLowerCase && hasNumber) {
        strength = 2;
    } else if (hasUpperCase && hasLowerCase) {
        strength = 1;
    }

    return strength;
}