//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

int main()
{
    char password[256];
    int i, strength = 0, min_length = 8;

    printf("Enter password: ");
    fgets(password, 256, stdin);

    // Check for minimum length
    if (strlen(password) < min_length)
    {
        printf("Error: Password must be at least %d characters long.\n", min_length);
        return 1;
    }

    // Check for uppercase letter
    for (i = 0; i < strlen(password); i++)
    {
        if (isupper(password[i]))
            strength++;
    }

    // Check for lowercase letter
    for (i = 0; i < strlen(password); i++)
    {
        if (islower(password[i]))
            strength++;
    }

    // Check for number
    for (i = 0; i < strlen(password); i++)
    {
        if (isdigit(password[i]))
            strength++;
    }

    // Check for special character
    for (i = 0; i < strlen(password); i++)
    {
        if (!isalnum(password[i]))
            strength++;
    }

    // Calculate password strength
    strength = strength / 4;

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
        default:
            printf("Error: Invalid password strength.\n");
            break;
    }

    return 0;
}