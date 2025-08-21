//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    char password[100];

    printf("Enter a password: ");
    fgets(password, 100, stdin);

    int strength = password_strength(password);

    switch (strength)
    {
        case 0:
            printf("Password is very weak. Please use a stronger password.\n");
            break;
        case 1:
            printf("Password is weak. Please use a stronger password.\n");
            break;
        case 2:
            printf("Password is moderate. It is acceptable, but could be improved.\n");
            break;
        case 3:
            printf("Password is strong. It is recommended.\n");
            break;
        case 4:
            printf("Password is very strong. It is highly recommended.\n");
            break;
    }

    return 0;
}

int password_strength(char *password)
{
    int length = strlen(password);

    if (length < 8)
    {
        return 0;
    }

    for (int i = 0; i < length; i++)
    {
        if (!isalnum(password[i]))
        {
            return 0;
        }
    }

    return 4;
}