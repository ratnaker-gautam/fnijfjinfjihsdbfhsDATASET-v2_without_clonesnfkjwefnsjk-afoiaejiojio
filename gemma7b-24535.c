//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: portable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 255

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    int password_length;
    int strength = 0;
    char *message = NULL;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    password_length = strlen(password);

    // Calculate password strength
    if (password_length >= 8)
    {
        strength++;
    }
    if (hasUppercase(password))
    {
        strength++;
    }
    if (hasNumber(password))
    {
        strength++;
    }
    if (hasSymbol(password))
    {
        strength++;
    }

    // Determine message based on strength
    switch (strength)
    {
        case 0:
            message = "Weak";
            break;
        case 1:
            message = "Fair";
            break;
        case 2:
            message = "Good";
            break;
        case 3:
            message = "Strong";
            break;
        default:
            message = "Excellent";
            break;
    }

    // Print password strength
    printf("Password strength: %s\n", message);

    return 0;
}

int hasUppercase(char *password)
{
    for (int i = 0; password[i] != '\0'; i++)
    {
        if (password[i] >= 'A' && password[i] <= 'Z')
        {
            return 1;
        }
    }
    return 0;
}

int hasNumber(char *password)
{
    for (int i = 0; password[i] != '\0'; i++)
    {
        if (password[i] >= '0' && password[i] <= '9')
        {
            return 1;
        }
    }
    return 0;
}

int hasSymbol(char *password)
{
    for (int i = 0; password[i] != '\0'; i++)
    {
        if (password[i] >= '!' && password[i] <= '~')
        {
            return 1;
        }
    }
    return 0;
}