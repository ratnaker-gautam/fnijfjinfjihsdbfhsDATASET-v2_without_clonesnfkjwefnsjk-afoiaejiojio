//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to check if a character is a letter
int is_letter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

// Function to check if a character is a digit
int is_digit(char c) {
    return c >= '0' && c <= '9';
}

// Function to check if a character is a special character
int is_special(char c) {
    return!is_letter(c) &&!is_digit(c);
}

// Function to check password strength
int check_password_strength(char *password) {
    int length = strlen(password);
    int has_letters = 0;
    int has_digits = 0;
    int has_special = 0;

    for (int i = 0; i < length; i++) {
        if (is_letter(password[i])) {
            has_letters = 1;
        } else if (is_digit(password[i])) {
            has_digits = 1;
        } else if (is_special(password[i])) {
            has_special = 1;
        }
    }

    if (length < 8) {
        return 1; // Password is too short
    } else if (!has_letters ||!has_digits ||!has_special) {
        return 2; // Password needs more variety
    } else {
        return 0; // Password is strong
    }
}

int main() {
    char password[MAX_LENGTH];

    printf("Enter your password: ");
    fgets(password, MAX_LENGTH, stdin);

    int result = check_password_strength(password);

    switch (result) {
        case 1:
            printf("Password is too short.\n");
            break;
        case 2:
            printf("Password needs more variety.\n");
            break;
        case 0:
            printf("Password is strong.\n");
            break;
    }

    return 0;
}