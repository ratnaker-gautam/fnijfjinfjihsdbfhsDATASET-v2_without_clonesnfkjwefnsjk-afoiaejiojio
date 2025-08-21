//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check the strength of a password
int checkPasswordStrength(char *password) {
    // Check length of password
    if (strlen(password) < 8)
        return 0;

    // Check for upper case letters
    int hasUpperCase = 0;
    for (int i = 0; password[i]!= '\0'; i++) {
        if (isupper(password[i])) {
            hasUpperCase = 1;
            break;
        }
    }
    if (!hasUpperCase)
        return 0;

    // Check for lower case letters
    int hasLowerCase = 0;
    for (int i = 0; password[i]!= '\0'; i++) {
        if (islower(password[i])) {
            hasLowerCase = 1;
            break;
        }
    }
    if (!hasLowerCase)
        return 0;

    // Check for digits
    int hasDigits = 0;
    for (int i = 0; password[i]!= '\0'; i++) {
        if (isdigit(password[i])) {
            hasDigits = 1;
            break;
        }
    }
    if (!hasDigits)
        return 0;

    // Check for special characters
    int hasSpecialChar = 0;
    for (int i = 0; password[i]!= '\0'; i++) {
        if (!isalnum(password[i])) {
            hasSpecialChar = 1;
            break;
        }
    }
    if (!hasSpecialChar)
        return 0;

    return 1;
}

int main() {
    char password[100];
    printf("Enter a password: ");
    fgets(password, 100, stdin);

    // Remove the newline character from the input
    password[strcspn(password, "\n")] = '\0';

    // Check password strength
    if (checkPasswordStrength(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}