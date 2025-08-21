//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 100

int main()
{
    char password[MAX_LENGTH + 1] = {0};
    int length = 0;
    int uppercase = 0;
    int lowercase = 0;
    int number = 0;
    int special_char = 0;

    printf("Enter your password: ");
    fgets(password, MAX_LENGTH + 1, stdin);
    length = strlen(password);

    // Check for uppercase letters
    for (int i = 0; i < length; i++)
    {
        if (isupper(password[i]))
        {
            uppercase = 1;
            break;
        }
    }

    // Check for lowercase letters
    for (int i = 0; i < length; i++)
    {
        if (islower(password[i]))
        {
            lowercase = 1;
            break;
        }
    }

    // Check for numbers
    for (int i = 0; i < length; i++)
    {
        if (isdigit(password[i]))
        {
            number = 1;
            break;
        }
    }

    // Check for special characters
    for (int i = 0; i < length; i++)
    {
        if (!isalnum(password[i]))
        {
            special_char = 1;
            break;
        }
    }

    // Determine password strength
    int strength = 0;

    if (length >= 8)
    {
        strength++;
    }

    if (uppercase)
    {
        strength++;
    }

    if (lowercase)
    {
        strength++;
    }

    if (number)
    {
        strength++;
    }

    if (special_char)
    {
        strength++;
    }

    if (strength == 0)
    {
        printf("Your password is very weak.\n");
    }
    else if (strength == 1)
    {
        printf("Your password is weak.\n");
    }
    else if (strength == 2)
    {
        printf("Your password is moderate.\n");
    }
    else if (strength == 3)
    {
        printf("Your password is strong.\n");
    }
    else if (strength == 4)
    {
        printf("Your password is very strong.\n");
    }

    return 0;
}