//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: genius
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define PASSWORD_LENGTH 20

int main()
{
    char password[PASSWORD_LENGTH];

    printf("Enter a password: ");
    fgets(password, PASSWORD_LENGTH, stdin);

    // Convert the password to uppercase
    for (int i = 0; i < PASSWORD_LENGTH; i++)
    {
        if (password[i] >= 'a' && password[i] <= 'z')
        {
            password[i] -= 32;
        }
    }

    // Check if the password meets the strength requirements
    int strength = 0;
    if (strlen(password) >= 8)
    {
        strength++;
    }
    if (hasUppercase(password))
    {
        strength++;
    }
    if (hasNumbers(password))
    {
        strength++;
    }
    if (hasSpecialCharacters(password))
    {
        strength++;
    }

    // Print the password strength
    switch (strength)
    {
        case 0:
            printf("Password strength: Weak\n");
            break;
        case 1:
            printf("Password strength: Moderate\n");
            break;
        case 2:
            printf("Password strength: Good\n");
            break;
        case 3:
            printf("Password strength: Strong\n");
            break;
        default:
            printf("Password strength: Unknown\n");
            break;
    }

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

int hasNumbers(char *password)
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

int hasSpecialCharacters(char *password)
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