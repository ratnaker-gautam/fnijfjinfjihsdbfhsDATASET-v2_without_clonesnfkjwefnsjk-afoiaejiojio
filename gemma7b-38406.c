//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main()
{
    char password[256];
    int strength = 0;

    printf("Enter a password: ");
    fgets(password, 256, stdin);

    // Check for minimum length
    if (strlen(password) < 8)
    {
        strength = strength - 1;
        printf("Password too short! Must be at least 8 characters.\n");
    }

    // Check for uppercase letter
    if (!strchr(password, 'A'))
    {
        strength = strength - 1;
        printf("Password needs an uppercase letter.\n");
    }

    // Check for lowercase letter
    if (!strchr(password, 'a'))
    {
        strength = strength - 1;
        printf("Password needs a lowercase letter.\n");
    }

    // Check for number
    if (!strchr(password, '0'))
    {
        strength = strength - 1;
        printf("Password needs a number.\n");
    }

    // Check for special character
    if (!strchr(password, '$'))
    {
        strength = strength - 1;
        printf("Password needs a special character.\n");
    }

    // Calculate strength
    strength = strength + 1;

    // Print strength
    printf("Password strength: %d/10\n", strength);

    return 0;
}