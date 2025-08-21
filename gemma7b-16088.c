//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

int main()
{
    system("clear");
    system("fortune -s");

    char password[1024];
    printf("Enter a password: ");
    fgets(password, 1024, stdin);

    int strength = strength_password(password);

    switch (strength)
    {
    case 0:
        printf("Your password is very weak, please use a stronger one.\n");
        break;
    case 1:
        printf("Your password is weak, please use a stronger one.\n");
        break;
    case 2:
        printf("Your password is moderate, but could be improved.\n");
        break;
    case 3:
        printf("Your password is strong, but could be improved.\n");
        break;
    case 4:
        printf("Your password is very strong, good job!\n");
        break;
    default:
        printf("Error.\n");
    }

    system("clear");
    system("fortune -s");

    return 0;
}

int strength_password(char *password)
{
    int strength = 0;
    int min_length = 8;

    if (strlen(password) >= min_length)
    {
        strength++;
    }

    if (has_upper(password))
    {
        strength++;
    }

    if (has_number(password))
    {
        strength++;
    }

    if (has_symbol(password))
    {
        strength++;
    }

    return strength;
}

int has_upper(char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= 'A' && str[i] <= 'Z')
        {
            return 1;
        }
    }

    return 0;
}

int has_number(char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= '0' && str[i] <= '9')
        {
            return 1;
        }
    }

    return 0;
}

int has_symbol(char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= '!' && str[i] <= '~')
        {
            return 1;
        }
    }

    return 0;
}