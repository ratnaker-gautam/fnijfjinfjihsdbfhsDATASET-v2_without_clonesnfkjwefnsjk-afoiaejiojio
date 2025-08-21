//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 255

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    int i, strength = 0;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    // Check for minimum length
    if (strlen(password) < 8)
    {
        printf("Password must be at least 8 characters long.\n");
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

    // Check for symbol
    for (i = 0; i < strlen(password); i++)
    {
        if (ispunct(password[i]))
            strength++;
    }

    // Calculate strength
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
    }

    return 0;
}