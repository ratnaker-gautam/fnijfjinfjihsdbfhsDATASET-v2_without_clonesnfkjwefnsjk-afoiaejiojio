//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: modular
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

    int strength = 0;

    if (has_upper_case && has_lower_case && has_numbers && has_symbols)
    {
        strength = 5;
    }
    else if (has_upper_case || has_lower_case || has_numbers || has_symbols)
    {
        strength = 3;
    }
    else
    {
        strength = 1;
    }

    printf("Password Strength: %d\n", strength);
}

int main()
{
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    check_password_strength(password);

    return 0;
}