//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int password_length;
    int i;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    password_length = strlen(password);

    // Check if password contains uppercase letters
    int has_uppercase = 0;
    for (i = 0; i < password_length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
            break;
        }
    }

    // Check if password contains lowercase letters
    int has_lowercase = 0;
    for (i = 0; i < password_length; i++) {
        if (islower(password[i])) {
            has_lowercase = 1;
            break;
        }
    }

    // Check if password contains digits
    int has_digits = 0;
    for (i = 0; i < password_length; i++) {
        if (isdigit(password[i])) {
            has_digits = 1;
            break;
        }
    }

    // Check if password contains special characters
    int has_special_chars = 0;
    for (i = 0; i < password_length; i++) {
        if (!isalnum(password[i])) {
            has_special_chars = 1;
            break;
        }
    }

    int password_strength = 0;

    if (password_length >= 8) {
        password_strength++;
    }

    if (has_uppercase) {
        password_strength++;
    }

    if (has_lowercase) {
        password_strength++;
    }

    if (has_digits) {
        password_strength++;
    }

    if (has_special_chars) {
        password_strength++;
    }

    if (password_strength <= 1) {
        printf("Weak password!\n");
    } else if (password_strength <= 3) {
        printf("Moderate password.\n");
    } else {
        printf("Strong password!\n");
    }

    return 0;
}