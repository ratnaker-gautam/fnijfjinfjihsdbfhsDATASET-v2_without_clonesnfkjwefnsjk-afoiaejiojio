//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    char password[256];
    int strength = 0;
    printf("Enter a password: ");
    fgets(password, 256, stdin);

    // Check for minimum length
    if (strlen(password) < 8)
    {
        strength = strength - 20;
    }

    // Check for uppercase letter
    if (!strchr(password, 'A'))
    {
        strength = strength - 10;
    }

    // Check for lowercase letter
    if (!strchr(password, 'a'))
    {
        strength = strength - 10;
    }

    // Check for number
    if (!strchr(password, '0') || !strchr(password, '9'))
    {
        strength = strength - 10;
    }

    // Check for special character
    if (!strchr(password, '$') || !strchr(password, '%') || !strchr(password, '^'))
    {
        strength = strength - 10;
    }

    // Calculate strength
    strength = strength / 10;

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