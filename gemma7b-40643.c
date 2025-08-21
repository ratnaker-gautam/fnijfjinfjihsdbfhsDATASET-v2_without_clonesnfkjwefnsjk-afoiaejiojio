//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define PASSWORD_LENGTH 20

int main()
{
    char password[PASSWORD_LENGTH];
    int i, strength = 0, found = 0;

    printf("Enter your password: ");
    fgets(password, PASSWORD_LENGTH, stdin);

    for (i = 0; i < PASSWORD_LENGTH && !found; i++)
    {
        if (password[i] >= 'a' && password[i] <= 'z')
        {
            strength++;
            found = 1;
        }
        else if (password[i] >= 'A' && password[i] <= 'Z')
        {
            strength++;
            found = 1;
        }
        else if (password[i] >= '0' && password[i] <= '9')
        {
            strength++;
            found = 1;
        }
        else if (password[i] == '$' || password[i] == '#' || password[i] == '%')
        {
            strength++;
            found = 1;
        }
    }

    if (strength >= 3)
    {
        printf("Your password is strong.\n");
    }
    else
    {
        printf("Your password is weak. Please use a stronger password.\n");
    }

    return 0;
}