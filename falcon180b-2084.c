//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_PASSWORD_LENGTH 50

bool is_password_strong(char* password);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter a password to check its strength:\n");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    if (is_password_strong(password)) {
        printf("Password is strong!\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}

bool is_password_strong(char* password) {
    // Check password length
    if (strlen(password) < 8) {
        return false;
    }

    // Check for uppercase letters
    bool has_uppercase = false;
    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            has_uppercase = true;
            break;
        }
    }
    if (!has_uppercase) {
        return false;
    }

    // Check for lowercase letters
    bool has_lowercase = false;
    for (int i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            has_lowercase = true;
            break;
        }
    }
    if (!has_lowercase) {
        return false;
    }

    // Check for numbers
    bool has_numbers = false;
    for (int i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            has_numbers = true;
            break;
        }
    }
    if (!has_numbers) {
        return false;
    }

    // Check for special characters
    bool has_special = false;
    for (int i = 0; i < strlen(password); i++) {
        if (!isalnum(password[i])) {
            has_special = true;
            break;
        }
    }
    if (!has_special) {
        return false;
    }

    return true;
}