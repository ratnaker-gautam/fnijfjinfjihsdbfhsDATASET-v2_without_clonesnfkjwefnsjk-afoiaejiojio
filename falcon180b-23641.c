//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;
    int complexity = 0;
    int has_digit = 0;
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_special_char = 0;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    // Check for length
    if (length < 8) {
        printf("Password is too short.\n");
        return 1;
    }

    // Check for complexity
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            has_digit = 1;
        } else if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isalpha(password[i]) == 0) {
            has_special_char = 1;
        }
    }

    // Check for complexity
    if (has_digit && has_uppercase && has_lowercase && has_special_char) {
        printf("Password is strong.\n");
        return 0;
    } else if (has_digit && has_uppercase && has_lowercase) {
        printf("Password is good.\n");
        return 0;
    } else if (has_digit && has_uppercase || has_digit && has_lowercase || has_uppercase && has_lowercase) {
        printf("Password is fair.\n");
        return 0;
    } else {
        printf("Password is weak.\n");
        return 1;
    }
}