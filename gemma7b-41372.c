//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 255

void password_strength(char *password)
{
    int password_length = strlen(password);
    int has_upper = 0;
    int has_lower = 0;
    int has_number = 0;
    int has_symbol = 0;

    for (int i = 0; i < password_length; i++)
    {
        char character = password[i];

        if (isupper(character))
        {
            has_upper = 1;
        }
        else if (islower(character))
        {
            has_lower = 1;
        }
        else if (isdigit(character))
        {
            has_number = 1;
        }
        else if (ispunct(character))
        {
            has_symbol = 1;
        }
    }

    int strength = 0;

    if (has_upper)
    {
        strength++;
    }
    if (has_lower)
    {
        strength++;
    }
    if (has_number)
    {
        strength++;
    }
    if (has_symbol)
    {
        strength++;
    }

    switch (strength)
    {
        case 0:
            printf("Password strength: Weak\n");
            break;
        case 1:
            printf("Password strength: Moderate\n");
            break;
        case 2:
            printf("Password strength: Good\n");
            break;
        case 3:
            printf("Password strength: Strong\n");
            break;
        default:
            printf("Password strength: Invalid\n");
            break;
    }
}

int main()
{
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    password_strength(password);

    return 0;
}