//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define PASSWORD_LENGTH 20

int main()
{
    char password[PASSWORD_LENGTH];
    printf("Enter your password: ");
    fgets(password, PASSWORD_LENGTH, stdin);

    // Check if password meets strength requirements
    int strength = check_password_strength(password);

    if (strength == 0)
    {
        printf("Your password is too weak. Please try again.\n");
    }
    else if (strength == 1)
    {
        printf("Your password is acceptable.\n");
    }
    else if (strength == 2)
    {
        printf("Your password is strong.\n");
    }
    else
    {
        printf("Your password is very strong.\n");
    }

    return 0;
}

int check_password_strength(char *password)
{
    int length = strlen(password);
    int has_number = 0;
    int has_symbol = 0;
    int has_upper_case = 0;
    int has_lower_case = 0;

    // Check for number
    for (int i = 0; i < length; i++)
    {
        if (password[i] >= '0' && password[i] <= '9')
        {
            has_number = 1;
        }
    }

    // Check for symbol
    for (int i = 0; i < length; i++)
    {
        if (password[i] >= '!' && password[i] <= '~')
        {
            has_symbol = 1;
        }
    }

    // Check for upper case
    for (int i = 0; i < length; i++)
    {
        if (password[i] >= 'A' && password[i] <= 'Z')
        {
            has_upper_case = 1;
        }
    }

    // Check for lower case
    for (int i = 0; i < length; i++)
    {
        if (password[i] >= 'a' && password[i] <= 'z')
        {
            has_lower_case = 1;
        }
    }

    // Calculate strength
    int strength = 0;
    if (has_number && has_symbol && has_upper_case && has_lower_case)
    {
        strength = 2;
    }
    else if (has_number || has_symbol || has_upper_case || has_lower_case)
    {
        strength = 1;
    }
    else
    {
        strength = 0;
    }

    return strength;
}