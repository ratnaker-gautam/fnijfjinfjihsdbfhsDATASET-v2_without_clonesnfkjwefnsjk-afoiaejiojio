//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_LEN 100

bool check_password_strength(char *password);

int main() {
    char password[MAX_LEN];

    printf("Enter a password: ");
    fgets(password, MAX_LEN, stdin);

    if (check_password_strength(password)) {
        printf("Password is strong!\n");
    } else {
        printf("Password is weak!\n");
    }

    return 0;
}

bool check_password_strength(char *password) {
    // Check for minimum length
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

    // Check for digits
    bool has_digits = false;
    for (int i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            has_digits = true;
            break;
        }
    }
    if (!has_digits) {
        return false;
    }

    // Check for special characters
    bool has_special_chars = false;
    char special_chars[] = "!@#$%^&*()_-+=[]{}\\|;:,.<>?/";
    for (int i = 0; i < strlen(password); i++) {
        bool found = false;
        for (int j = 0; j < strlen(special_chars); j++) {
            if (password[i] == special_chars[j]) {
                found = true;
                break;
            }
        }
        if (found) {
            has_special_chars = true;
            break;
        }
    }
    if (!has_special_chars) {
        return false;
    }

    return true;
}