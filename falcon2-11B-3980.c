//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: brave
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Function to check the strength of a password
bool checkPasswordStrength(char *password) {
    int len = strlen(password);

    // Check if the password is empty or not
    if (len == 0) {
        return false;
    }

    // Check if the password contains any lowercase characters
    if (!strchr("abcdefghijklmnopqrstuvwxyz", toupper(password[0]))) {
        return false;
    }

    // Check if the password contains any uppercase characters
    if (!strchr("ABCDEFGHIJKLMNOPQRSTUVWXYZ", password[0])) {
        return false;
    }

    // Check if the password contains any numbers
    if (!strchr("0123456789", password[0])) {
        return false;
    }

    // Check if the password contains any special characters
    if (!strchr("!@#$%^&*()-_=+[{]}\|;:'\",<.>/?~`", password[0])) {
        return false;
    }

    // Check if the password contains at least one symbol and one number
    if (!strchr("!@#$%^&*()-_=+[{]}\|;:'\",<.>/?~`", password[0]) ||
       !strchr("0123456789", password[0])) {
        return false;
    }

    // Check if the password contains at least one uppercase and one lowercase character
    if (!strchr("ABCDEFGHIJKLMNOPQRSTUVWXYZ", toupper(password[0])) ||
       !strchr("abcdefghijklmnopqrstuvwxyz", password[0])) {
        return false;
    }

    // Check if the password contains at least one digit and one symbol
    if (!strchr("0123456789", password[0]) ||
       !strchr("!@#$%^&*()-_=+[{]}\|;:'\",<.>/?~`", password[0])) {
        return false;
    }

    // Check if the password contains at least one uppercase and one lowercase character and one digit and one symbol
    if (!strchr("ABCDEFGHIJKLMNOPQRSTUVWXYZ", toupper(password[0])) ||
       !strchr("abcdefghijklmnopqrstuvwxyz", password[0]) ||
       !strchr("0123456789", password[0]) ||
       !strchr("!@#$%^&*()-_=+[{]}\|;:'\",<.>/?~`", password[0])) {
        return false;
    }

    // Check if the password contains at least two special characters
    if (strchr("!@#$%^&*()-_=+[{]}\|;:'\",<.>/?~`", password[0]) == 0) {
        return false;
    }

    // Check if the password contains at least one uppercase character and one lowercase character and one digit and one symbol
    if (!strchr("ABCDEFGHIJKLMNOPQRSTUVWXYZ", toupper(password[0])) ||
       !strchr("abcdefghijklmnopqrstuvwxyz", password[0]) ||
       !strchr("0123456789", password[0]) ||
       !strchr("!@#$%^&*()-_=+[{]}\|;:'\",<.>/?~`", password[0])) {
        return false;
    }

    return true;
}

int main() {
    char password[50];

    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    if (checkPasswordStrength(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}