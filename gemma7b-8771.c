//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <crypt.h>

#define PASSWORD_MINIMUM_LENGTH 8

int main()
{
    char password[PASSWORD_MINIMUM_LENGTH];
    int strength = 0;

    printf("Enter a password: ");
    fgets(password, PASSWORD_MINIMUM_LENGTH, stdin);

    // Calculate password strength
    strength = calculate_password_strength(password);

    // Display password strength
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

int calculate_password_strength(char *password)
{
    int length = strlen(password);
    int strength = 0;

    // Check password length
    if (length >= PASSWORD_MINIMUM_LENGTH)
    {
        strength++;
    }

    // Check for uppercase letters
    for (int i = 0; i < length; i++)
    {
        if (isupper(password[i]))
        {
            strength++;
        }
    }

    // Check for lowercase letters
    for (int i = 0; i < length; i++)
    {
        if (islower(password[i]))
        {
            strength++;
        }
    }

    // Check for numbers
    for (int i = 0; i < length; i++)
    {
        if (isdigit(password[i]))
        {
            strength++;
        }
    }

    // Check for special characters
    for (int i = 0; i < length; i++)
    {
        if (!isalnum(password[i]))
        {
            strength++;
        }
    }

    return strength;
}