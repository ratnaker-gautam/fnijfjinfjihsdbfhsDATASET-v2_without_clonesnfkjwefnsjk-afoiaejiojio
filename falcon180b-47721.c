//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 32
#define MIN_PASSWORD_LENGTH 8
#define MAX_ALLOWED_ATTEMPTS 5
#define DELAY_SECONDS 2

bool is_password_strong(const char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int attempts = 0;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    while (!is_password_strong(password) && attempts < MAX_ALLOWED_ATTEMPTS) {
        printf("Password is not strong enough. Please try again.\n");
        printf("Enter a password: ");
        fgets(password, MAX_PASSWORD_LENGTH, stdin);
        attempts++;

        if (attempts == MAX_ALLOWED_ATTEMPTS) {
            printf("Too many attempts. Exiting.\n");
            return 1;
        }
    }

    printf("Password is strong enough.\n");
    return 0;
}

bool is_password_strong(const char *password) {
    int length = strlen(password);

    if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
        return false;
    }

    int has_uppercase = false;
    int has_lowercase = false;
    int has_digit = false;
    int has_special = false;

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
        } else if (isalnum(c)) {
            has_special = true;
        }
    }

    return (has_uppercase && has_lowercase && has_digit && has_special);
}