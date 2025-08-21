//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void check_password_strength(char *password)
{
    int password_length = strlen(password);
    int has_upper = 0, has_lower = 0, has_number = 0, has_symbol = 0;

    for (int i = 0; i < password_length; i++)
    {
        char character = password[i];

        if (character >= 'A' && character <= 'Z')
        {
            has_upper = 1;
        }
        else if (character >= 'a' && character <= 'z')
        {
            has_lower = 1;
        }
        else if (character >= '0' && character <= '9')
        {
            has_number = 1;
        }
        else if (character >= '!' && character <= '~')
        {
            has_symbol = 1;
        }
    }

    if (has_upper && has_lower && has_number && has_symbol)
    {
        printf("Your password is strong.\n");
    }
    else
    {
        printf("Your password is weak. Please use a stronger password.\n");
    }
}

int main()
{
    char password[256];

    printf("Enter your password: ");
    fgets(password, 256, stdin);

    check_password_strength(password);

    return 0;
}