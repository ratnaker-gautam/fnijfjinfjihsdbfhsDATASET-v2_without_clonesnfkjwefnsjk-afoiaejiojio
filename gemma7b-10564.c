//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 255

void main()
{
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your post-apocalyptic password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    int password_strength = calculate_password_strength(password);

    switch (password_strength)
    {
        case 0:
            printf("Your password is as weak as a tumbleweed in a hurricane.\n");
            break;
        case 1:
            printf("Your password is as strong as a rusty blade.\n");
            break;
        case 2:
            printf("Your password is as secure as a vault door in a medieval castle.\n");
            break;
        case 3:
            printf("Your password is as impenetrable as a fortress in the sky.\n");
            break;
        default:
            printf("Error: Invalid password strength.\n");
            break;
    }
}

int calculate_password_strength(char *password)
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

    if (password_length >= 8)
    {
        strength++;
    }
    if (has_upper_case)
    {
        strength++;
    }
    if (has_lower_case)
    {
        strength++;
    }
    if (has_numbers)
    {
        strength++;
    }
    if (has_symbols)
    {
        strength++;
    }

    return strength;
}