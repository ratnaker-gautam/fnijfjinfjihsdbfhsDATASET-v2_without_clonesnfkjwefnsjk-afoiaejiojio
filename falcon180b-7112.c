//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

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
    return c == '!' || c == '@' || c == '#' || c == '$' ||
           c == '%' || c == '^' || c == '&' || c == '*' ||
           c == '(' || c == ')' || c == '-' || c == '+' ||
           c == '=' || c == '[' || c == ']' || c == '{' ||
           c == '}' || c == '|' || c == ';' || c == ':' ||
           c == '"' || c == '\'' || c == ',' || c == '.' ||
           c == '?' || c == '<' || c == '>';
}

// Function to check if a password is strong
int is_strong_password(char *password) {
    int has_letter = 0;
    int has_digit = 0;
    int has_special = 0;
    int length = strlen(password);

    // Check if the password contains at least one letter, one digit, and one special character
    for (int i = 0; i < length; i++) {
        if (is_letter(password[i])) {
            has_letter = 1;
        } else if (is_digit(password[i])) {
            has_digit = 1;
        } else if (is_special(password[i])) {
            has_special = 1;
        }
    }

    // Check if the password is at least 8 characters long
    if (length < 8) {
        return 0;
    }

    // If all conditions are met, the password is strong
    return 1;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    // Get the password from the user
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    // Remove the newline character from the end of the password
    password[strcspn(password, "\n")] = '\0';

    // Check if the password is strong
    if (is_strong_password(password)) {
        printf("Your password is strong!\n");
    } else {
        printf("Your password is weak.\n");
    }

    return 0;
}