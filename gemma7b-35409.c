//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: curious
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

int main()
{

    char password[100];
    int password_length;
    int strength = 0;

    printf("Enter a password: ");
    fgets(password, 100, stdin);
    password_length = strlen(password);

    if (password_length < 8)
    {
        strength = strength - 10;
    }

    if (hasUppercase(password) == 0)
    {
        strength = strength - 20;
    }

    if (hasNumber(password) == 0)
    {
        strength = strength - 30;
    }

    if (hasSymbol(password) == 0)
    {
        strength = strength - 40;
    }

    if (strength < 0)
    {
        printf("Your password is too weak. Please try again.\n");
    }
    else
    {
        printf("Your password is strong. You can use it.\n");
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