//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 255

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    int password_length;

    printf("Enter password: ");
    password_length = getpass(password);

    if (password_length < 8)
    {
        printf("Error: password too short.\n");
    }
    else if (has_digit(password) == 0)
    {
        printf("Error: password lacks digits.\n");
    }
    else if (has_upper(password) == 0)
    {
        printf("Error: password lacks uppercase letters.\n");
    }
    else if (is_special(password) == 0)
    {
        printf("Error: password lacks special characters.\n");
    }
    else
    {
        printf("Password acceptable.\n");
    }

    return 0;
}

int has_digit(char *password)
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

int has_upper(char *password)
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

int is_special(char *password)
{
    for (int i = 0; password[i] != '\0'; i++)
    {
        if (!isalnum(password[i]) && password[i] != '_')
        {
            return 1;
        }
    }

    return 0;
}