//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 20

int is_password_valid(char *password) {
    int length = strlen(password);
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special = 0;

    if (length < 8) {
        printf("Password should be at least 8 characters long.\n");
        return 0;
    }

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            if (isupper(c)) {
                has_uppercase = 1;
            } else {
                has_lowercase = 1;
            }
        } else if (isdigit(c)) {
            has_digit = 1;
        } else {
            has_special = 1;
        }
    }

    if (!has_uppercase) {
        printf("Password should contain at least one uppercase letter.\n");
        return 0;
    }

    if (!has_lowercase) {
        printf("Password should contain at least one lowercase letter.\n");
        return 0;
    }

    if (!has_digit) {
        printf("Password should contain at least one digit.\n");
        return 0;
    }

    if (!has_special) {
        printf("Password should contain at least one special character.\n");
        return 0;
    }

    return 1;
}

int main() {
    char password[MAX_LENGTH];
    printf("Enter your password: ");
    fgets(password, MAX_LENGTH, stdin);

    int is_valid = is_password_valid(password);

    if (is_valid) {
        printf("Your password is strong.\n");
    } else {
        printf("Your password is weak.\n");
    }

    return 0;
}