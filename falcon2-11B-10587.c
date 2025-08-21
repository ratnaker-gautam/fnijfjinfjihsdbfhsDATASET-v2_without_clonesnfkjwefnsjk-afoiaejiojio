//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to check password strength
int checkPasswordStrength(char* password, int passwordLength) {
    // Check if password length is at least 8 characters
    if (passwordLength < 8) {
        return 0;
    }

    // Check if password contains at least one uppercase letter
    if (strchr("ABCDEFGHIJKLMNOPQRSTUVWXYZ", password[0]) == NULL) {
        return 0;
    }

    // Check if password contains at least one lowercase letter
    if (strchr("abcdefghijklmnopqrstuvwxyz", password[0]) == NULL) {
        return 0;
    }

    // Check if password contains at least one digit
    if (strchr("0123456789", password[0]) == NULL) {
        return 0;
    }

    // Check if password contains at least one special character
    if (strchr("!@#$%^&*()_+{}|:\"<>?,./;~`-=[]\\", password[0]) == NULL) {
        return 0;
    }

    // Check if password contains at least one non-alphanumeric character
    if (strchr("^$%!@#$%^&*()_+{}|:\"<>?,./;~`-=[]\\", password[0]) == NULL) {
        return 0;
    }

    return 1;
}

int main() {
    char password[50];
    int passwordLength;

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    passwordLength = strlen(password);

    int strength = checkPasswordStrength(password, passwordLength);

    if (strength == 1) {
        printf("Password is strong\n");
    } else {
        printf("Password is weak\n");
    }

    return 0;
}