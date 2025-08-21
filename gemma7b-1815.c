//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PASSWORD_MIN_LENGTH 8

int main()
{
    char password[PASSWORD_MIN_LENGTH];

    printf("Enter a password: ");
    fgets(password, PASSWORD_MIN_LENGTH, stdin);

    int password_strength = check_password_strength(password);

    switch (password_strength)
    {
        case 0:
            printf("Your password is very weak. Please use a stronger password.\n");
            break;
        case 1:
            printf("Your password is weak. Please use a stronger password.\n");
            break;
        case 2:
            printf("Your password is moderately strong. It could be improved.\n");
            break;
        case 3:
            printf("Your password is strong. It meets all the requirements.\n");
            break;
        default:
            printf("Error: invalid password strength.\n");
            break;
    }

    return 0;
}

int check_password_strength(char *password)
{
    int password_strength = 0;

    if (strlen(password) < PASSWORD_MIN_LENGTH)
    {
        password_strength = 0;
    }
    else if (has_upper_case(password) && has_lower_case(password) && has_number(password))
    {
        password_strength = 3;
    }
    else if (has_upper_case(password) || has_lower_case(password) || has_number(password))
    {
        password_strength = 2;
    }
    else
    {
        password_strength = 1;
    }

    return password_strength;
}

int has_upper_case(char *password)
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

int has_lower_case(char *password)
{
    for (int i = 0; password[i] != '\0'; i++)
    {
        if (password[i] >= 'a' && password[i] <= 'z')
        {
            return 1;
        }
    }

    return 0;
}

int has_number(char *password)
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