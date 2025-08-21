//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: synchronous
#include <stdio.h>
#include <string.h>

// function to check password strength
int checkPasswordStrength(char *password) {
    int len = strlen(password);
    int minLength = 8;
    int upperCase = 0;
    int lowerCase = 0;
    int specialChar = 0;
    int digit = 0;

    // check password length
    if (len < minLength) {
        return 0;
    }

    // check for uppercase letters
    for (int i = 0; i < len; i++) {
        if (isupper(password[i])) {
            upperCase++;
        }
    }

    // check for lowercase letters
    for (int i = 0; i < len; i++) {
        if (islower(password[i])) {
            lowerCase++;
        }
    }

    // check for special characters
    for (int i = 0; i < len; i++) {
        if (!isalnum(password[i])) {
            specialChar++;
        }
    }

    // check for digits
    for (int i = 0; i < len; i++) {
        if (isdigit(password[i])) {
            digit++;
        }
    }

    // check for password strength
    if (upperCase == 0 || lowerCase == 0 || specialChar == 0 || digit == 0) {
        return 0;
    }
    return 1;
}

int main() {
    char password[100];
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';  // remove newline character

    if (checkPasswordStrength(password) == 1) {
        printf("Your password is strong!\n");
    } else {
        printf("Your password is weak!\n");
    }
    return 0;
}