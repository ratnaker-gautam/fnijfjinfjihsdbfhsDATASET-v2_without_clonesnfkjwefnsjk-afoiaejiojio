//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main()
{
    char password[256];
    printf("Enter password: ");
    fgets(password, 256, stdin);

    int password_strength = check_password_strength(password);

    switch (password_strength)
    {
        case 0:
            printf("Password is very weak.\n");
            break;
        case 1:
            printf("Password is weak.\n");
            break;
        case 2:
            printf("Password is medium.\n");
            break;
        case 3:
            printf("Password is strong.\n");
            break;
        case 4:
            printf("Password is very strong.\n");
            break;
    }

    return 0;
}

int check_password_strength(char *password)
{
    int strength = 0;
    int min_length = 8;
    int has_upper = 0;
    int has_number = 0;
    int has_symbol = 0;

    if (strlen(password) >= min_length)
    {
        strength++;
    }

    for (int i = 0; i < strlen(password); i++)
    {
        if (isupper(password[i]))
        {
            has_upper = 1;
        }
        else if (isdigit(password[i]))
        {
            has_number = 1;
        }
        else if (ispunct(password[i]))
        {
            has_symbol = 1;
        }
    }

    if (has_upper)
    {
        strength++;
    }

    if (has_number)
    {
        strength++;
    }

    if (has_symbol)
    {
        strength++;
    }

    return strength;
}