//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: peaceful
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PASSWORD_LENGTH 64
#define MIN_PASSWORD_LENGTH 8

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length = 0;
    int uppercase = 0;
    int lowercase = 0;
    int number = 0;
    int special = 0;
    int strength = 0;
    int i;

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    // Check if password contains uppercase letters
    for (i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase = 1;
            break;
        }
    }

    // Check if password contains lowercase letters
    for (i = 0; i < length; i++) {
        if (islower(password[i])) {
            lowercase = 1;
            break;
        }
    }

    // Check if password contains numbers
    for (i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            number = 1;
            break;
        }
    }

    // Check if password contains special characters
    for (i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            special = 1;
            break;
        }
    }

    // Calculate password strength
    if (length < MIN_PASSWORD_LENGTH) {
        printf("Password is too short. Please enter a password with at least %d characters.\n", MIN_PASSWORD_LENGTH);
        return 1;
    } else if (uppercase && lowercase && number && special) {
        strength = 4;
        printf("Congratulations! Your password is very strong.\n");
    } else if (uppercase && lowercase && number) {
        strength = 3;
        printf("Your password is strong.\n");
    } else if (uppercase && lowercase) {
        strength = 2;
        printf("Your password is fair.\n");
    } else if (number && special) {
        strength = 2;
        printf("Your password is fair.\n");
    } else if (uppercase || lowercase || number || special) {
        strength = 1;
        printf("Your password is weak.\n");
    } else {
        strength = 0;
        printf("Your password is very weak.\n");
    }

    return 0;
}