//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: multivariable
#include <stdio.h>
#include <string.h>

int main() {
    char password[100];
    int len = 0;
    int i = 0;
    int upperCase = 0;
    int lowerCase = 0;
    int digit = 0;
    int specialChar = 0;
    int minLength = 8;
    int maxLength = 20;

    // get password from user
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    // remove newline character
    password[strcspn(password, "\n")] = '\0';

    // check length of password
    len = strlen(password);
    if (len < minLength || len > maxLength) {
        printf("Password length must be between %d and %d characters.\n", minLength, maxLength);
        return 0;
    }

    // check for uppercase letters
    for (i = 0; i < len; i++) {
        if (isupper(password[i])) {
            upperCase++;
        }
    }
    if (upperCase < 1) {
        printf("Password must contain at least one uppercase letter.\n");
        return 0;
    }

    // check for lowercase letters
    for (i = 0; i < len; i++) {
        if (islower(password[i])) {
            lowerCase++;
        }
    }
    if (lowerCase < 1) {
        printf("Password must contain at least one lowercase letter.\n");
        return 0;
    }

    // check for digits
    for (i = 0; i < len; i++) {
        if (isdigit(password[i])) {
            digit++;
        }
    }
    if (digit < 1) {
        printf("Password must contain at least one digit.\n");
        return 0;
    }

    // check for special characters
    for (i = 0; i < len; i++) {
        if (!isalnum(password[i])) {
            specialChar++;
        }
    }
    if (specialChar < 1) {
        printf("Password must contain at least one special character.\n");
        return 0;
    }

    printf("Password is strong.\n");
    return 0;
}