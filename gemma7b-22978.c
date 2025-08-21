//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    char password[20];

    printf("Welcome to the Last Hope Password Checker!\n");
    printf("Please enter your password: ");

    fgets(password, 20, stdin);

    int strength = check_password_strength(password);

    switch (strength)
    {
        case 0:
            printf("Your password is too weak. Please use a stronger password.\n");
            break;
        case 1:
            printf("Your password is weak. It should be longer or contain more special characters.\n");
            break;
        case 2:
            printf("Your password is good. It is long and contains a mix of letters and numbers.\n");
            break;
        case 3:
            printf("Your password is strong. It is very long and contains a high number of special characters.\n");
            break;
    }

    return 0;
}

int check_password_strength(char *password)
{
    int length = strlen(password);
    int has_letter = 0;
    int has_number = 0;
    int has_special_char = 0;

    for (int i = 0; i < length; i++)
    {
        if (isupper(password[i]) || islower(password[i]))
        {
            has_letter = 1;
        }
        else if (isdigit(password[i]))
        {
            has_number = 1;
        }
        else if (ispunct(password[i]))
        {
            has_special_char = 1;
        }
    }

    if (length < 8)
    {
        return 0;
    }
    else if (has_letter && has_number)
    {
        return 2;
    }
    else if (has_letter || has_number)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}