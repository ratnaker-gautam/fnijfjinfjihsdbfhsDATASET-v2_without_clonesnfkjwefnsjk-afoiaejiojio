//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: calm
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_PASSWORD_LENGTH 100
#define MIN_PASSWORD_LENGTH 8

bool is_valid_password(char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    if (is_valid_password(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}

bool is_valid_password(char *password) {
    int length = strlen(password);
    if (length < MIN_PASSWORD_LENGTH) {
        return false;
    }

    bool has_uppercase = false;
    bool has_lowercase = false;
    bool has_digit = false;
    bool has_special_char = false;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            if (isupper(c)) {
                has_uppercase = true;
            } else {
                has_lowercase = true;
            }
        } else if (isdigit(c)) {
            has_digit = true;
        } else if (!isalnum(c)) {
            has_special_char = true;
        }
    }

    if (has_uppercase && has_lowercase && has_digit && has_special_char) {
        return true;
    } else {
        return false;
    }
}