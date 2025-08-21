//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 64

int is_valid_password(char *password) {
    int length = strlen(password);

    if (length < 8 || length > MAX_PASSWORD_LENGTH) {
        printf("Password must be between 8 and %d characters long.\n", MAX_PASSWORD_LENGTH);
        return 0;
    }

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special_char = 0;

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_number = 1;
        } else if (!isalnum(password[i])) {
            has_special_char = 1;
        }
    }

    if (!has_uppercase ||!has_lowercase ||!has_number ||!has_special_char) {
        printf("Password must contain at least one uppercase letter, one lowercase letter, one number, and one special character.\n");
        return 0;
    }

    return 1;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter a password to check its strength:\n");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    if (is_valid_password(password)) {
        printf("Password is strong.\n");
    }

    return 0;
}