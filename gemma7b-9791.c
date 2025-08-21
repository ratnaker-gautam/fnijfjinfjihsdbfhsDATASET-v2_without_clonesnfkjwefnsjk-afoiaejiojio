//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 1024

int main()
{
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    int password_strength = check_password_strength(password);

    switch (password_strength)
    {
        case 0:
            printf("Your password is extremely weak. Please use a stronger password.\n");
            break;
        case 1:
            printf("Your password is weak. Please use a stronger password.\n");
            break;
        case 2:
            printf("Your password is moderate. It could be stronger.\n");
            break;
        case 3:
            printf("Your password is strong. It meets the recommended criteria.\n");
            break;
        case 4:
            printf("Your password is very strong. It is highly unlikely to be cracked.\n");
            break;
        default:
            printf("Error: invalid password strength.\n");
            break;
    }

    return 0;
}

int check_password_strength(char *password)
{
    int password_length = strlen(password);

    if (password_length < 8)
    {
        return 0;
    }

    if (has_upper_case(password))
    {
        return 1;
    }

    if (has_number(password))
    {
        return 2;
    }

    if (has_special_character(password))
    {
        return 3;
    }

    return 4;
}

int has_upper_case(char *password)
{
    for (int i = 0; i < strlen(password); i++)
    {
        if (isupper(password[i]))
        {
            return 1;
        }
    }

    return 0;
}

int has_number(char *password)
{
    for (int i = 0; i < strlen(password); i++)
    {
        if (isdigit(password[i]))
        {
            return 1;
        }
    }

    return 0;
}

int has_special_character(char *password)
{
    for (int i = 0; i < strlen(password); i++)
    {
        if (!isalnum(password[i]))
        {
            return 1;
        }
    }

    return 0;
}