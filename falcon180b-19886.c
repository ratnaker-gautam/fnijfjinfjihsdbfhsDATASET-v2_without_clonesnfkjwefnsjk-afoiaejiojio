//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100
#define MIN_PASSWORD_LENGTH 8

// Function to check if a character is a letter or a number
int is_valid_character(char c) {
    return (isalpha(c) || isdigit(c));
}

// Function to check if a password contains at least one uppercase letter, one lowercase letter, one number, and one special character
int is_strong_password(char *password) {
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special_character = 0;

    for (int i = 0; i < strlen(password); i++) {
        char c = password[i];

        if (isupper(c)) {
            has_uppercase = 1;
        } else if (islower(c)) {
            has_lowercase = 1;
        } else if (isdigit(c)) {
            has_number = 1;
        } else if (!isalnum(c)) {
            has_special_character = 1;
        }
    }

    return (has_uppercase && has_lowercase && has_number && has_special_character);
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    int password_length = strlen(password);

    if (password_length < MIN_PASSWORD_LENGTH) {
        printf("Password must be at least %d characters long.\n", MIN_PASSWORD_LENGTH);
        return 1;
    }

    if (!is_strong_password(password)) {
        printf("Password must contain at least one uppercase letter, one lowercase letter, one number, and one special character.\n");
        return 1;
    }

    printf("Password is strong.\n");
    return 0;
}