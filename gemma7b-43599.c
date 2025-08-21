//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 255

void check_password_strength(char *password)
{
    int password_length = strlen(password);
    int has_upper_case = 0;
    int has_lower_case = 0;
    int has_numbers = 0;
    int has_symbols = 0;

    for (int i = 0; i < password_length; i++)
    {
        if (isupper(password[i]))
        {
            has_upper_case = 1;
        }
        else if (islower(password[i]))
        {
            has_lower_case = 1;
        }
        else if (isdigit(password[i]))
        {
            has_numbers = 1;
        }
        else if (ispunct(password[i]))
        {
            has_symbols = 1;
        }
    }

    if (password_length < 8)
    {
        printf("Error: Password is too short.\n");
    }
    else if (!has_upper_case)
    {
        printf("Error: Password needs an uppercase letter.\n");
    }
    else if (!has_lower_case)
    {
        printf("Error: Password needs a lowercase letter.\n");
    }
    else if (!has_numbers)
    {
        printf("Error: Password needs a number.\n");
    }
    else if (!has_symbols)
    {
        printf("Error: Password needs a symbol.\n");
    }
    else
    {
        printf("Password is strong.\n");
    }
}

int main()
{
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    check_password_strength(password);

    return 0;
}