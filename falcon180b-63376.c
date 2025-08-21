//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 1024

/* Function to check if the given character is a letter */
int is_letter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

/* Function to check if the given character is a digit */
int is_digit(char c) {
    return c >= '0' && c <= '9';
}

/* Function to check if the given character is a special character */
int is_special_char(char c) {
    return!is_letter(c) &&!is_digit(c);
}

/* Function to check if the given password is strong enough */
int is_strong_password(char *password) {
    int length = strlen(password);
    int has_letter = 0, has_digit = 0, has_special_char = 0;

    /* Check if the password contains at least one letter */
    for (int i = 0; i < length; i++) {
        if (is_letter(password[i])) {
            has_letter = 1;
            break;
        }
    }

    /* Check if the password contains at least one digit */
    for (int i = 0; i < length; i++) {
        if (is_digit(password[i])) {
            has_digit = 1;
            break;
        }
    }

    /* Check if the password contains at least one special character */
    for (int i = 0; i < length; i++) {
        if (is_special_char(password[i])) {
            has_special_char = 1;
            break;
        }
    }

    /* Check if the password is at least 8 characters long */
    if (length < 8) {
        return 0;
    }

    /* Check if the password contains at least one letter, one digit, and one special character */
    if (!has_letter ||!has_digit ||!has_special_char) {
        return 0;
    }

    return 1;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    /* Prompt the user to enter a password */
    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    /* Remove the newline character from the password */
    password[strcspn(password, "\n")] = '\0';

    /* Check if the password is strong enough */
    if (is_strong_password(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}