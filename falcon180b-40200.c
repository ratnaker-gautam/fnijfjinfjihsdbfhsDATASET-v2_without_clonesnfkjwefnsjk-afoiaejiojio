//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 100
#define MIN_PASSWORD_LENGTH 8

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;
    int strength;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    length = strlen(password);

    if (length < MIN_PASSWORD_LENGTH) {
        printf("Password is too short.\n");
        return 1;
    }

    strength = 0;

    // Check for lowercase letters
    if (strspn(password, "abcdefghijklmnopqrstuvwxyz") > 0) {
        strength++;
    }

    // Check for uppercase letters
    if (strspn(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") > 0) {
        strength++;
    }

    // Check for digits
    if (strspn(password, "0123456789") > 0) {
        strength++;
    }

    // Check for special characters
    if (strspn(password, "!@#$%^&*()_+-=[]{}|;:,.<>?") > 0) {
        strength++;
    }

    switch (strength) {
        case 0:
            printf("Password is very weak.\n");
            break;
        case 1:
            printf("Password is weak.\n");
            break;
        case 2:
            printf("Password is average.\n");
            break;
        case 3:
            printf("Password is strong.\n");
            break;
        case 4:
            printf("Password is very strong.\n");
            break;
        default:
            printf("Password strength could not be determined.\n");
            break;
    }

    return 0;
}