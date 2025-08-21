//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main()
{
    char password[256];

    printf("Enter a password: ");
    fgets(password, 256, stdin);

    int strength = 0;

    // Check for uppercase letter
    if (strpbrk(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") != NULL)
    {
        strength++;
    }

    // Check for lowercase letter
    if (strpbrk(password, "abcdefghijklmnopqrstuvwxyz") != NULL)
    {
        strength++;
    }

    // Check for number
    if (strpbrk(password, "0123456789") != NULL)
    {
        strength++;
    }

    // Check for special character
    if (strpbrk(password, "!@#$%^&*()_+-={}[]|\\:;") != NULL)
    {
        strength++;
    }

    // Check for minimum length
    if (strlen(password) >= 8)
    {
        strength++;
    }

    // Print password strength
    switch (strength)
    {
        case 0:
            printf("Password strength: Weak\n");
            break;
        case 1:
            printf("Password strength: Moderate\n");
            break;
        case 2:
            printf("Password strength: Good\n");
            break;
        case 3:
            printf("Password strength: Strong\n");
            break;
        case 4:
            printf("Password strength: Excellent\n");
            break;
    }

    return 0;
}