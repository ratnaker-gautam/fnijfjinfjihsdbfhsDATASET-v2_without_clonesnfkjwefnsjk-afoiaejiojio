//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWORD_LENGTH 255

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    int password_length, i, strength = 0;
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    password_length = strlen(password);

    // Check for minimum length
    if (password_length < 8)
    {
        printf("Error: Password too short. Minimum 8 characters required.\n");
        return 1;
    }

    // Check for uppercase letter
    for (i = 0; i < password_length; i++)
    {
        if (isupper(password[i]))
            strength++;
    }

    // Check for lowercase letter
    for (i = 0; i < password_length; i++)
    {
        if (islower(password[i]))
            strength++;
    }

    // Check for number
    for (i = 0; i < password_length; i++)
    {
        if (isdigit(password[i]))
            strength++;
    }

    // Check for special character
    for (i = 0; i < password_length; i++)
    {
        if (!isalnum(password[i]))
            strength++;
    }

    // Calculate strength percentage
    strength = strength * 100 / password_length;

    // Print strength
    printf("Password strength: %d%%", strength);

    return 0;
}