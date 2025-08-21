//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: ephemeral
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 100

int is_password_strong(char *password);

int main() {
    char password[MAX_LENGTH];

    printf("Enter password: ");
    fgets(password, MAX_LENGTH, stdin);

    if (is_password_strong(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}

int is_password_strong(char *password) {
    int length = strlen(password);
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special = 0;

    for (int i = 0; i < length; i++) {
        char c = password[i];

        if (isupper(c)) {
            has_uppercase = 1;
        } else if (islower(c)) {
            has_lowercase = 1;
        } else if (isdigit(c)) {
            has_number = 1;
        } else if (isalnum(c)) {
            has_special = 1;
        }
    }

    if (length >= 8 && has_uppercase && has_lowercase && has_number && has_special) {
        return 1;
    } else {
        return 0;
    }
}