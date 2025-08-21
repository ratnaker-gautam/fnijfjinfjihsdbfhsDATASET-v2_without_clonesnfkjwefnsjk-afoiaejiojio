//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: immersive
/*
 * Password Strength Checker
 * Immersive Program
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 100

int check_password_strength(char *password) {
    int length = strlen(password);
    int uppercase_count = 0, lowercase_count = 0, digit_count = 0, special_count = 0;
    int password_strength = 0;

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase_count++;
        } else if (islower(password[i])) {
            lowercase_count++;
        } else if (isdigit(password[i])) {
            digit_count++;
        } else {
            special_count++;
        }
    }

    if (length < 8) {
        password_strength = 0;
    } else if (length < 12) {
        password_strength = 1;
    } else {
        password_strength = 2;
    }

    if (uppercase_count > 0) {
        password_strength++;
    }

    if (lowercase_count > 0) {
        password_strength++;
    }

    if (digit_count > 0) {
        password_strength++;
    }

    if (special_count > 0) {
        password_strength++;
    }

    return password_strength;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    int password_strength = check_password_strength(password);
    switch (password_strength) {
        case 0:
            printf("Your password is weak.\n");
            break;
        case 1:
            printf("Your password is moderate.\n");
            break;
        case 2:
            printf("Your password is strong.\n");
            break;
        case 3:
            printf("Your password is very strong.\n");
            break;
        case 4:
            printf("Your password is extremely strong.\n");
            break;
        default:
            printf("Your password is invalid.\n");
    }

    return 0;
}