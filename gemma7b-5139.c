//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char password[256];
    int strength = 0;

    printf("Enter a password: ");
    fgets(password, 256, stdin);

    // Check for minimum length
    if (strlen(password) < 8)
    {
        strength -= 1;
    }

    // Check for uppercase letter
    if (!strchr(password, 'A'))
    {
        strength -= 1;
    }

    // Check for lowercase letter
    if (!strchr(password, 'a'))
    {
        strength -= 1;
    }

    // Check for number
    if (!strchr(password, '0') || !strchr(password, '9'))
    {
        strength -= 1;
    }

    // Check for special character
    if (!strchr(password, '!'))
    {
        strength -= 1;
    }

    // Print strength
    switch (strength)
    {
        case 5:
            printf("Password strength: Very strong\n");
            break;
        case 4:
            printf("Password strength: Strong\n");
            break;
        case 3:
            printf("Password strength: Moderate\n");
            break;
        case 2:
            printf("Password strength: Weak\n");
            break;
        case 1:
            printf("Password strength: Very weak\n");
            break;
        default:
            printf("Error\n");
            break;
    }

    return 0;
}