//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: imaginative
#include <stdio.h>
#include <string.h>

// Function to check the password strength
int checkPasswordStrength(char *password) {
    int strength = 0;

    // Check length of password
    if (strlen(password) < 8)
        strength++;

    // Check if password contains at least one uppercase letter
    if (strchr("ABCDEFGHIJKLMNOPQRSTUVWXYZ", password[0]) == NULL)
        strength++;

    // Check if password contains at least one lowercase letter
    if (strchr("abcdefghijklmnopqrstuvwxyz", password[0]) == NULL)
        strength++;

    // Check if password contains at least one number
    if (strchr("0123456789", password[0]) == NULL)
        strength++;

    // Check if password contains at least one special character
    if (strchr("!@#$%^&*()-+", password[0]) == NULL)
        strength++;

    return strength;
}

// Main function
int main() {
    char password[50];
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    // Remove newline character from password
    password[strcspn(password, "\n")] = '\0';

    // Check password strength
    int strength = checkPasswordStrength(password);

    if (strength == 0)
        printf("Password is too weak. Try again!\n");
    else if (strength == 4)
        printf("Password is strong.\n");
    else if (strength == 3)
        printf("Password is good.\n");
    else if (strength == 2)
        printf("Password is acceptable.\n");
    else if (strength == 1)
        printf("Password is very weak.\n");
    else
        printf("Password is very strong.\n");

    return 0;
}