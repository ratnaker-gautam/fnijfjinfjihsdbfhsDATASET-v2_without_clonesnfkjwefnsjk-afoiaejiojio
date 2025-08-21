//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// function to check password strength
int checkPasswordStrength(char* password) {
    int length = strlen(password);
    int upperCaseCount = 0, lowerCaseCount = 0, digitCount = 0, specialCharCount = 0;

    // check for uppercase letters
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            upperCaseCount++;
        }
    }

    // check for lowercase letters
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            lowerCaseCount++;
        }
    }

    // check for digits
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            digitCount++;
        }
    }

    // check for special characters
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            specialCharCount++;
        }
    }

    if (length < 8) {
        return 0;
    }

    if (upperCaseCount < 1 || lowerCaseCount < 1 || digitCount < 1 || specialCharCount < 1) {
        return 0;
    }

    return 1;
}

int main() {
    char password[100];
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    if (checkPasswordStrength(password)) {
        printf("Password strength: Strong\n");
    } else {
        printf("Password strength: Weak\n");
    }

    return 0;
}