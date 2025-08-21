//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

int is_valid_password(char *password) {
    // Check for minimum length
    int length = strlen(password);
    if (length < 8) {
        printf("Password must be at least 8 characters long.\n");
        return 0;
    }

    // Check for special characters
    char special_chars[] = "!@#$%^&*()_+-={}[]:;<>,.?/";
    int has_special_char = 0;
    for (int i = 0; i < length; i++) {
        if (strchr(special_chars, tolower(password[i]))!= NULL) {
            has_special_char = 1;
            break;
        }
    }
    if (!has_special_char) {
        printf("Password must contain at least one special character.\n");
        return 0;
    }

    // Check for uppercase letters
    int has_uppercase_letter = 0;
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase_letter = 1;
            break;
        }
    }
    if (!has_uppercase_letter) {
        printf("Password must contain at least one uppercase letter.\n");
        return 0;
    }

    // Check for lowercase letters
    int has_lowercase_letter = 0;
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            has_lowercase_letter = 1;
            break;
        }
    }
    if (!has_lowercase_letter) {
        printf("Password must contain at least one lowercase letter.\n");
        return 0;
    }

    // Check for digits
    int has_digit = 0;
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            has_digit = 1;
            break;
        }
    }
    if (!has_digit) {
        printf("Password must contain at least one digit.\n");
        return 0;
    }

    return 1;
}

int main() {
    char password[MAX_LENGTH];
    printf("Enter your password: ");
    fgets(password, MAX_LENGTH, stdin);
    int is_valid = is_valid_password(password);
    if (is_valid) {
        printf("Password is valid.\n");
    } else {
        printf("Password is invalid.\n");
    }
    return 0;
}