//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_PASSWORD_LENGTH 100

bool isPasswordStrong(char* password);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    if (isPasswordStrong(password)) {
        printf("Your password is strong!\n");
    } else {
        printf("Your password is weak.\n");
    }

    return 0;
}

bool isPasswordStrong(char* password) {
    // check password length
    int length = strlen(password);
    if (length < 8) {
        return false;
    }

    // check for uppercase letters
    bool hasUppercase = false;
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUppercase = true;
            break;
        }
    }
    if (!hasUppercase) {
        return false;
    }

    // check for lowercase letters
    bool hasLowercase = false;
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            hasLowercase = true;
            break;
        }
    }
    if (!hasLowercase) {
        return false;
    }

    // check for numbers
    bool hasNumbers = false;
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            hasNumbers = true;
            break;
        }
    }
    if (!hasNumbers) {
        return false;
    }

    // check for special characters
    bool hasSpecialChars = false;
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            hasSpecialChars = true;
            break;
        }
    }
    if (!hasSpecialChars) {
        return false;
    }

    return true;
}