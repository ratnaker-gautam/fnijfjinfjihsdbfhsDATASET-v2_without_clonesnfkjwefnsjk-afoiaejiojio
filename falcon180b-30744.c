//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length = 0;
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special_char = 0;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    // Check for uppercase letter
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
            break;
        }
    }

    // Check for lowercase letter
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            has_lowercase = 1;
            break;
        }
    }

    // Check for number
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            has_number = 1;
            break;
        }
    }

    // Check for special character
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            has_special_char = 1;
            break;
        }
    }

    int password_strength = 0;
    if (length >= 8) {
        password_strength++;
    }
    if (has_uppercase) {
        password_strength++;
    }
    if (has_lowercase) {
        password_strength++;
    }
    if (has_number) {
        password_strength++;
    }
    if (has_special_char) {
        password_strength++;
    }

    if (password_strength == 0) {
        printf("Weak password\n");
    } else if (password_strength == 1) {
        printf("Average password\n");
    } else if (password_strength == 2) {
        printf("Good password\n");
    } else {
        printf("Strong password\n");
    }

    return 0;
}