//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define PASSWORD_MAX_LENGTH 255

char password_strength_check(char *password)
{
    int password_length = strlen(password);
    char has_upper = 0, has_lower = 0, has_number = 0, has_symbol = 0;

    if (password_length < 8)
    {
        return 'F';
    }

    for (int i = 0; i < password_length; i++)
    {
        if (isupper(password[i]))
        {
            has_upper = 1;
        }
        else if (islower(password[i]))
        {
            has_lower = 1;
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

    if (has_upper && has_lower && has_number && has_symbol)
    {
        return 'A';
    }
    else
    {
        return 'F';
    }
}

int main()
{
    char password[PASSWORD_MAX_LENGTH];

    printf("Enter your password: ");
    fgets(password, PASSWORD_MAX_LENGTH, stdin);

    char password_strength = password_strength_check(password);

    switch (password_strength)
    {
        case 'A':
            printf("Your password is very strong.\n");
            break;
        case 'F':
            printf("Your password is not strong enough.\n");
            break;
    }

    return 0;
}