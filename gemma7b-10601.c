//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 255

int main()
{
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    int password_strength = check_password_strength(password);

    switch (password_strength)
    {
        case 0:
            printf("Your password is weak. Please use a stronger password.\n");
            break;
        case 1:
            printf("Your password is moderately strong. It could be improved.\n");
            break;
        case 2:
            printf("Your password is strong. It meets all the recommended criteria.\n");
            break;
        default:
            printf("Error: Invalid password strength.\n");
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

    if (password_length >= 16)
    {
        return 2;
    }

    if (has_special_characters(password))
    {
        return 1;
    }

    return 0;
}

int has_special_characters(char *password)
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