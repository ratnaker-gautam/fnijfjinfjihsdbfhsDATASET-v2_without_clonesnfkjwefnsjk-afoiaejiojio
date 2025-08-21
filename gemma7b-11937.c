//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char password[256];
    int password_strength = 0;
    int i = 0;

    printf("Enter a password: ");
    fgets(password, 256, stdin);

    // Check for minimum length
    if (strlen(password) < 8)
    {
        password_strength = -1;
    }
    else
    {
        // Check for uppercase letter
        for (i = 0; i < strlen(password); i++)
        {
            if (isupper(password[i]))
            {
                password_strength++;
            }
        }

        // Check for lowercase letter
        for (i = 0; i < strlen(password); i++)
        {
            if (islower(password[i]))
            {
                password_strength++;
            }
        }

        // Check for number
        for (i = 0; i < strlen(password); i++)
        {
            if (isdigit(password[i]))
            {
                password_strength++;
            }
        }

        // Check for symbol
        for (i = 0; i < strlen(password); i++)
        {
            if (ispunct(password[i]))
            {
                password_strength++;
            }
        }

        // Calculate strength
        if (password_strength >= 3)
        {
            password_strength = 5;
        }
    }

    // Print strength
    switch (password_strength)
    {
        case -1:
            printf("Password too short. Please use at least 8 characters.\n");
            break;
        case 0:
            printf("Weak password. Please use more characters or symbols.\n");
            break;
        case 1:
            printf("Good password. Use more characters or symbols for better strength.\n");
            break;
        case 2:
            printf("Strong password. Use uppercase and lowercase letters, numbers, and symbols.\n");
            break;
        case 5:
            printf("Excellent password. Use all of the above characters for maximum strength.\n");
            break;
    }

    return 0;
}