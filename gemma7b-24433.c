//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 128

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    int password_length;

    printf("Enter a password: ");
    scanf("%s", password);
    password_length = strlen(password);

    if (password_length < 8)
    {
        printf("Password must be at least 8 characters long.\n");
    }
    else if (password_length > MAX_PASSWORD_LENGTH)
    {
        printf("Password is too long. Maximum length is %d characters.\n", MAX_PASSWORD_LENGTH);
    }
    else
    {
        int strength = check_password_strength(password);

        switch (strength)
        {
            case 0:
                printf("Password is weak.\n");
                break;
            case 1:
                printf("Password is fair.\n");
                break;
            case 2:
                printf("Password is good.\n");
                break;
            case 3:
                printf("Password is strong.\n");
                break;
            default:
                printf("Error: Invalid password strength.\n");
                break;
        }
    }

    return 0;
}

int check_password_strength(char *password)
{
    int password_length = strlen(password);
    int has_number = 0;
    int has_letter = 0;
    int has_symbol = 0;

    for (int i = 0; i < password_length; i++)
    {
        if (password[i] >= '0' && password[i] <= '9')
        {
            has_number = 1;
        }
        else if (password[i] >= 'a' && password[i] <= 'z')
        {
            has_letter = 1;
        }
        else if (password[i] >= '!' && password[i] <= '~')
        {
            has_symbol = 1;
        }
    }

    if (has_number && has_letter && has_symbol)
    {
        return 3;
    }
    else if (has_number || has_letter || has_symbol)
    {
        return 2;
    }
    else
    {
        return 0;
    }
}