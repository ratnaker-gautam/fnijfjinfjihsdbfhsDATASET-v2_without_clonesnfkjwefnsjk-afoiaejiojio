//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PASSWORD_LENGTH 1024

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    int password_length;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    password_length = strlen(password);

    if (password_length < 8)
    {
        printf("Error: Password must be at least 8 characters long.\n");
    }
    else if (hasLowercase(password) && hasUppercase(password) && hasNumber(password) && hasSymbol(password))
    {
        printf("Password is strong.\n");
    }
    else
    {
        printf("Error: Password is not strong.\n");
    }

    return 0;
}

int hasLowercase(char *password)
{
    for (int i = 0; password[i] != '\0'; i++)
    {
        if (islower(password[i]))
        {
            return 1;
        }
    }

    return 0;
}

int hasUppercase(char *password)
{
    for (int i = 0; password[i] != '\0'; i++)
    {
        if (isupper(password[i]))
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
        if (isdigit(password[i]))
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
        if (!isalnum(password[i]))
        {
            return 1;
        }
    }

    return 0;
}