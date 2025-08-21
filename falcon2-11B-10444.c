//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: lively
#include <stdio.h>
#include <string.h>

// Function to check password strength
int checkPasswordStrength(char *password) {
    int length = strlen(password);

    // Check for length
    if (length < 8)
        return 0;

    // Check for uppercase letters
    int hasUppercase = 0;
    for (int i = 0; i < length; i++) {
        if (password[i] >= 65 && password[i] <= 90)
            hasUppercase = 1;
    }
    if (!hasUppercase)
        return 0;

    // Check for lowercase letters
    int hasLowercase = 0;
    for (int i = 0; i < length; i++) {
        if (password[i] >= 97 && password[i] <= 122)
            hasLowercase = 1;
    }
    if (!hasLowercase)
        return 0;

    // Check for digits
    int hasDigit = 0;
    for (int i = 0; i < length; i++) {
        if (password[i] >= 48 && password[i] <= 57)
            hasDigit = 1;
    }
    if (!hasDigit)
        return 0;

    // Check for special characters
    int hasSpecialChar = 0;
    for (int i = 0; i < length; i++) {
        if ((password[i] >= 33 && password[i] <= 47) ||
                (password[i] >= 58 && password[i] <= 64) ||
                (password[i] >= 91 && password[i] <= 96) ||
                (password[i] >= 123 && password[i] <= 126))
            hasSpecialChar = 1;
    }
    if (!hasSpecialChar)
        return 0;

    return 1;
}

int main() {
    char password[100];
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);

    // Remove the newline character from the input
    password[strcspn(password, "\n")] = '\0';

    if (checkPasswordStrength(password))
        printf("Password is strong\n");
    else
        printf("Password is weak\n");

    return 0;
}