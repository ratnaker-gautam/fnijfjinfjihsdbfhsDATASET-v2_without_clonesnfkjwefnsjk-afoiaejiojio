//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 256

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    int password_length = 0;

    printf("Welcome to the Last Hope Password Checker!\n");
    printf("Please enter your password: ");

    // Get the password from the user
    password_length = getpass(password, MAX_PASSWORD_LENGTH);

    // Check if the password is strong
    int is_strong = is_password_strong(password, password_length);

    // Print the results
    if (is_strong)
    {
        printf("Your password is strong.\n");
    }
    else
    {
        printf("Your password is weak. Please use a stronger password.\n");
    }

    return 0;
}

int is_password_strong(char *password, int password_length)
{
    // Minimum length of the password
    if (password_length < 8)
    {
        return 0;
    }

    // Presence of uppercase letter
    if (!has_upper_case(password))
    {
        return 0;
    }

    // Presence of lowercase letter
    if (!has_lower_case(password))
    {
        return 0;
    }

    // Presence of number
    if (!has_number(password))
    {
        return 0;
    }

    // No special characters
    if (has_special_characters(password))
    {
        return 0;
    }

    return 1;
}

int has_upper_case(char *password)
{
    for (int i = 0; password[i] != '\0'; i++)
    {
        if (password[i] >= 'A' && password[i] <= 'Z')
        {
            return 1;
        }
    }

    return 0;
}

int has_lower_case(char *password)
{
    for (int i = 0; password[i] != '\0'; i++)
    {
        if (password[i] >= 'a' && password[i] <= 'z')
        {
            return 1;
        }
    }

    return 0;
}

int has_number(char *password)
{
    for (int i = 0; password[i] != '\0'; i++)
    {
        if (password[i] >= '0' && password[i] <= '9')
        {
            return 1;
        }
    }

    return 0;
}

int has_special_characters(char *password)
{
    for (int i = 0; password[i] != '\0'; i++)
    {
        if (password[i] >= '!' && password[i] <= '~')
        {
            return 1;
        }
    }

    return 0;
}