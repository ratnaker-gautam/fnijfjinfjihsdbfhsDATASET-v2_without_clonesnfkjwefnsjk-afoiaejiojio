//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: future-proof
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 100

/**
 * Checks if the given string is a valid password.
 * @param password The password to check.
 * @return 1 if the password is valid, 0 otherwise.
 */
int is_valid_password(const char* password) {
    // Check for minimum length
    if (strlen(password) < 8) {
        return 0;
    }

    // Check for special characters
    const char* special_chars = "!@#$%^&*()_+";
    int has_special_char = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (strchr(special_chars, password[i])!= NULL) {
            has_special_char = 1;
            break;
        }
    }
    if (!has_special_char) {
        return 0;
    }

    // Check for uppercase letters
    int has_uppercase = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
            break;
        }
    }
    if (!has_uppercase) {
        return 0;
    }

    // Check for lowercase letters
    int has_lowercase = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            has_lowercase = 1;
            break;
        }
    }
    if (!has_lowercase) {
        return 0;
    }

    // Check for digits
    int has_digit = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            has_digit = 1;
            break;
        }
    }
    if (!has_digit) {
        return 0;
    }

    return 1;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    int is_valid = is_valid_password(password);
    if (is_valid) {
        printf("Password is valid.\n");
    } else {
        printf("Password is not valid.\n");
    }
    return 0;
}