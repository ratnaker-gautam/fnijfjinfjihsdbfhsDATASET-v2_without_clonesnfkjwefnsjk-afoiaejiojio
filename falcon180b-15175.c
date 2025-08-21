//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define LENGTH 8

int main() {
    char password[LENGTH];
    int score = 0;

    printf("Welcome to the post-apocalyptic password strength checker!\n\n");

    printf("Please enter your password: ");
    fgets(password, LENGTH, stdin);
    password[strcspn(password, "\n")] = '\0';

    if (strlen(password) < LENGTH) {
        printf("Password must be at least %d characters long.\n", LENGTH);
        return 1;
    }

    if (!isalpha(password[0])) {
        printf("Password must start with a letter.\n");
        return 1;
    }

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special_char = 0;

    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        }
        else if (islower(password[i])) {
            has_lowercase = 1;
        }
        else if (isdigit(password[i])) {
            has_number = 1;
        }
        else if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '^' || password[i] == '&' || password[i] == '*') {
            has_special_char = 1;
        }
    }

    if (!has_uppercase) {
        printf("Password must contain at least one uppercase letter.\n");
        return 1;
    }

    if (!has_lowercase) {
        printf("Password must contain at least one lowercase letter.\n");
        return 1;
    }

    if (!has_number) {
        printf("Password must contain at least one number.\n");
        return 1;
    }

    if (!has_special_char) {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    printf("Your password is strong!\n");
    return 0;
}