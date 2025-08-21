//GEMINI-pro DATASET v1.0 Category: Password Strength Checker ; Style: Donald Knuth
/*
 * Donald Knuth's Password Strength Checker
 * by John Doe
 * 2023-02-28
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // Define the password criteria
    int min_length = 8;
    int max_length = 32;
    int min_lowercase = 1;
    int min_uppercase = 1;
    int min_digits = 1;
    int min_symbols = 1;

    // Get the password from the user
    char password[max_length + 1];
    printf("Enter your password: ");
    fgets(password, max_length + 1, stdin);

    // Remove the newline character from the password
    password[strcspn(password, "\n")] = '\0';

    // Check the password length
    if (strlen(password) < min_length) {
        printf("Your password must be at least %d characters long.\n", min_length);
        return 1;
    } else if (strlen(password) > max_length) {
        printf("Your password must be no more than %d characters long.\n", max_length);
        return 1;
    }

    // Check the password for lowercase letters
    int lowercase_count = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (password[i] >= 'a' && password[i] <= 'z') {
            lowercase_count++;
        }
    }
    if (lowercase_count < min_lowercase) {
        printf("Your password must contain at least %d lowercase letter(s).\n", min_lowercase);
        return 1;
    }

    // Check the password for uppercase letters
    int uppercase_count = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (password[i] >= 'A' && password[i] <= 'Z') {
            uppercase_count++;
        }
    }
    if (uppercase_count < min_uppercase) {
        printf("Your password must contain at least %d uppercase letter(s).\n", min_uppercase);
        return 1;
    }

    // Check the password for digits
    int digit_count = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (password[i] >= '0' && password[i] <= '9') {
            digit_count++;
        }
    }
    if (digit_count < min_digits) {
        printf("Your password must contain at least %d digit(s).\n", min_digits);
        return 1;
    }

    // Check the password for symbols
    int symbol_count = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (!((password[i] >= 'a' && password[i] <= 'z') || (password[i] >= 'A' && password[i] <= 'Z') || (password[i] >= '0' && password[i] <= '9'))) {
            symbol_count++;
        }
    }
    if (symbol_count < min_symbols) {
        printf("Your password must contain at least %d symbol(s).\n", min_symbols);
        return 1;
    }

    // The password meets all the criteria
    printf("Your password is strong!\n");
    return 0;
}