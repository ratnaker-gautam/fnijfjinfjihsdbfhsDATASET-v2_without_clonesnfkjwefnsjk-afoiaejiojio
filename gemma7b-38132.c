//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main()
{
    char password[256];
    int strength = 0;

    printf("Enter password: ");
    fgets(password, 256, stdin);

    // Check for minimum length
    if (strlen(password) < 8)
    {
        strength = strength - 1;
    }

    // Check for uppercase letter
    if (strpbrk(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") != NULL)
    {
        strength = strength + 1;
    }

    // Check for lowercase letter
    if (strpbrk(password, "abcdefghijklmnopqrstuvwxyz") != NULL)
    {
        strength = strength + 1;
    }

    // Check for number
    if (strpbrk(password, "0123456789") != NULL)
    {
        strength = strength + 1;
    }

    // Check for special character
    if (strpbrk(password, "!@#$%^&*())_+-={}[]|\\:") != NULL)
    {
        strength = strength + 1;
    }

    // Print strength
    switch (strength)
    {
        case 0:
            printf("Password strength: Weak\n");
            break;
        case 1:
            printf("Password strength: Moderate\n");
            break;
        case 2:
            printf("Password strength: Strong\n");
            break;
        case 3:
            printf("Password strength: Very Strong\n");
            break;
    }

    return 0;
}