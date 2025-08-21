//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char password[256];

    printf("Enter a password: ");
    fgets(password, 256, stdin);

    int strength = checkPasswordStrength(password);

    switch (strength)
    {
        case 0:
            printf("Password is too weak. Please use at least 8 characters and include numbers and symbols.\n");
            break;
        case 1:
            printf("Password is moderately weak. Please use more characters and include numbers or symbols.\n");
            break;
        case 2:
            printf("Password is strong. It meets all the recommended criteria.\n");
            break;
        case 3:
            printf("Password is very strong. It is highly unlikely to be cracked.\n");
            break;
    }

    return 0;
}

int checkPasswordStrength(char *password)
{
    int strength = 0;
    int length = strlen(password);

    if (length >= 8)
    {
        strength++;
    }

    for (int i = 0; i < length; i++)
    {
        if (isupper(password[i]) || islower(password[i]) || isdigit(password[i]) || password[i] == '$' || password[i] == '#')
        {
            strength++;
        }
    }

    return strength;
}