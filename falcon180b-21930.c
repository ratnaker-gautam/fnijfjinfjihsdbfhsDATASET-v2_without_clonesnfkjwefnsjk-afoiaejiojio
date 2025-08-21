//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: calm
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length, i;

    printf("Please enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    // Remove newline character from input
    password[strcspn(password, "\n")] = '\0';

    length = strlen(password);

    // Check if password is too short
    if (length < 8) {
        printf("Password is too short.\n");
        return 0;
    }

    // Create a flag to indicate if password contains at least one uppercase letter
    int has_uppercase = 0;

    // Check if password contains at least one uppercase letter
    for (i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
            break;
        }
    }

    // Create a flag to indicate if password contains at least one lowercase letter
    int has_lowercase = 0;

    // Check if password contains at least one lowercase letter
    for (i = 0; i < length; i++) {
        if (islower(password[i])) {
            has_lowercase = 1;
            break;
        }
    }

    // Create a flag to indicate if password contains at least one digit
    int has_digit = 0;

    // Check if password contains at least one digit
    for (i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            has_digit = 1;
            break;
        }
    }

    // Create a flag to indicate if password contains at least one special character
    int has_special_char = 0;

    // Check if password contains at least one special character
    for (i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            has_special_char = 1;
            break;
        }
    }

    // Check if password meets all the criteria
    if ((has_uppercase && has_lowercase && has_digit && has_special_char) || length >= 16) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}