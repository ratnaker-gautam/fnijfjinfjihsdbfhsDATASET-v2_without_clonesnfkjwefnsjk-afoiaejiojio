//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

int main() {
    char password[MAX_LENGTH];
    int strength = 0;

    printf("Enter your password: ");
    fgets(password, MAX_LENGTH, stdin);

    // Remove newline character from input
    password[strcspn(password, "\n")] = '\0';

    int length = strlen(password);

    // Check for minimum length
    if (length < 8) {
        printf("Password must be at least 8 characters long.\n");
        return 1;
    }

    // Check for uppercase letters
    if (strspn(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") == length) {
        strength++;
    }

    // Check for lowercase letters
    if (strspn(password, "abcdefghijklmnopqrstuvwxyz") == length) {
        strength++;
    }

    // Check for numbers
    if (strspn(password, "0123456789") == length) {
        strength++;
    }

    // Check for special characters
    if (strspn(password, "!@#$%^&*()_+-=[]{}|;:,.<>?") == length) {
        strength++;
    }

    printf("Password strength: ");
    switch (strength) {
        case 0:
            printf("Very Weak\n");
            break;
        case 1:
            printf("Weak\n");
            break;
        case 2:
            printf("Moderate\n");
            break;
        case 3:
            printf("Strong\n");
            break;
        case 4:
            printf("Very Strong\n");
            break;
    }

    return 0;
}