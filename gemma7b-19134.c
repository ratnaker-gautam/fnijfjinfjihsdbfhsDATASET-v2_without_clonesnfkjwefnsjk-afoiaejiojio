//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define PASSWORD_MIN_LENGTH 8
#define PASSWORD_MAX_LENGTH 64

int main()
{
    char password[PASSWORD_MAX_LENGTH];

    printf("Enter a password: ");
    fgets(password, PASSWORD_MAX_LENGTH, stdin);

    int password_strength = check_password_strength(password);

    switch (password_strength)
    {
        case 0:
            printf("Password is too weak.\n");
            break;
        case 1:
            printf("Password is somewhat weak.\n");
            break;
        case 2:
            printf("Password is strong.\n");
            break;
        case 3:
            printf("Password is very strong.\n");
            break;
        default:
            printf("Error.\n");
            break;
    }

    return 0;
}

int check_password_strength(char *password)
{
    int password_length = strlen(password);
    int has_numbers = 0;
    int has_letters = 0;
    int has_symbols = 0;

    if (password_length < PASSWORD_MIN_LENGTH)
    {
        return 0;
    }

    for (int i = 0; i < password_length; i++)
    {
        if (password[i] >= '0' && password[i] <= '9')
        {
            has_numbers = 1;
        }
        else if (password[i] >= 'a' && password[i] <= 'z')
        {
            has_letters = 1;
        }
        else if (password[i] >= 'A' && password[i] <= 'Z')
        {
            has_letters = 1;
        }
        else if (password[i] >= '!' && password[i] <= '~')
        {
            has_symbols = 1;
        }
    }

    if (has_numbers && has_letters && has_symbols)
    {
        return 3;
    }
    else if (has_numbers || has_letters || has_symbols)
    {
        return 2;
    }
    else
    {
        return 1;
    }
}