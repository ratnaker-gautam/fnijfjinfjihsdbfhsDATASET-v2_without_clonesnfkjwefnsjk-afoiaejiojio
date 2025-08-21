//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 100

enum PasswordStrength {
    Weak,
    Medium,
    Strong
};

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int passwordLength;
    int hasDigit, hasLowerCase, hasUpperCase, hasSpecialChar;
    enum PasswordStrength strength;

    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    passwordLength = strlen(password);

    // Check for digit
    hasDigit = 0;
    for (int i = 0; i < passwordLength; i++) {
        if (isdigit(password[i])) {
            hasDigit = 1;
            break;
        }
    }

    // Check for lowercase letter
    hasLowerCase = 0;
    for (int i = 0; i < passwordLength; i++) {
        if (islower(password[i])) {
            hasLowerCase = 1;
            break;
        }
    }

    // Check for uppercase letter
    hasUpperCase = 0;
    for (int i = 0; i < passwordLength; i++) {
        if (isupper(password[i])) {
            hasUpperCase = 1;
            break;
        }
    }

    // Check for special character
    hasSpecialChar = 0;
    for (int i = 0; i < passwordLength; i++) {
        if (!isalnum(password[i])) {
            hasSpecialChar = 1;
            break;
        }
    }

    // Determine password strength
    if (passwordLength < 8) {
        strength = Weak;
    } else if (hasDigit && hasLowerCase && hasUpperCase && hasSpecialChar) {
        strength = Strong;
    } else {
        strength = Medium;
    }

    switch (strength) {
        case Weak:
            printf("Weak password\n");
            break;
        case Medium:
            printf("Medium password\n");
            break;
        case Strong:
            printf("Strong password\n");
            break;
    }

    return 0;
}