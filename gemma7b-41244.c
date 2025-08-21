//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    char password[20];
    int i, strength = 0, hasNumbers = 0, hasUppercase = 0, hasLowercase = 0;

    printf("Enter your password: ");
    fgets(password, 20, stdin);

    for (i = 0; password[i] != '\0'; i++)
    {
        if (password[i] >= 'a' && password[i] <= 'z')
        {
            hasLowercase = 1;
        }
        else if (password[i] >= 'A' && password[i] <= 'Z')
        {
            hasUppercase = 1;
        }
        else if (password[i] >= '0' && password[i] <= '9')
        {
            hasNumbers = 1;
        }
    }

    if (hasNumbers && hasLowercase && hasUppercase)
    {
        strength = 3;
    }
    else if (hasNumbers || hasLowercase || hasUppercase)
    {
        strength = 2;
    }
    else
    {
        strength = 1;
    }

    switch (strength)
    {
        case 3:
            printf("Your password is very strong.\n");
            break;
        case 2:
            printf("Your password is strong.\n");
            break;
        case 1:
            printf("Your password is weak. Please use a stronger password.\n");
            break;
    }

    return 0;
}