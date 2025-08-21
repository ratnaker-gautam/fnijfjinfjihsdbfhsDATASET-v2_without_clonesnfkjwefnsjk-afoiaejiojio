//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: lively
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define PASSWORD_MIN_LENGTH 8

int main()
{
    char password[PASSWORD_MIN_LENGTH];

    printf("Please enter your password: ");
    scanf("%s", password);

    int strength = check_password_strength(password);

    switch (strength)
    {
        case 0:
            printf("Your password is extremely weak. Please use a stronger password.\n");
            break;
        case 1:
            printf("Your password is weak. It should be longer or contain more characters.\n");
            break;
        case 2:
            printf("Your password is fair. It is long enough, but could be improved.\n");
            break;
        case 3:
            printf("Your password is strong. It is long, contains numbers and letters, and is difficult to guess.\n");
            break;
        case 4:
            printf("Your password is very strong. It is long, contains numbers, letters, and symbols, and is highly difficult to guess.\n");
            break;
    }

    return 0;
}

int check_password_strength(char *password)
{
    int length = strlen(password);
    int has_numbers = 0;
    int has_letters = 0;
    int has_symbols = 0;

    for (int i = 0; i < length; i++)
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

    if (length < PASSWORD_MIN_LENGTH)
    {
        return 0;
    }

    if (has_numbers && has_letters)
    {
        return 3;
    }

    if (has_numbers || has_letters)
    {
        return 2;
    }

    return 1;
}