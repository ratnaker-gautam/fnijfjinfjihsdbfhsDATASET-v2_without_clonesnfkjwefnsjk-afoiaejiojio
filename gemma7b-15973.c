//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    char password[256];

    printf("Enter a password: ");
    fgets(password, 256, stdin);

    int strength = check_password_strength(password);

    switch (strength)
    {
        case 0:
            printf("Password is very weak. Please use a stronger password.\n");
            break;
        case 1:
            printf("Password is weak. Please use a stronger password.\n");
            break;
        case 2:
            printf("Password is moderate. You can use this password, but it could be improved.\n");
            break;
        case 3:
            printf("Password is strong. It is recommended to use this password.\n");
            break;
        case 4:
            printf("Password is very strong. It is highly recommended to use this password.\n");
            break;
    }

    return 0;
}

int check_password_strength(char *password)
{
    int strength = 0;
    int min_length = 8;
    int has_upper = 0;
    int has_number = 0;
    int has_symbol = 0;

    if (strlen(password) >= min_length)
    {
        strength++;
    }

    for (int i = 0; i < strlen(password); i++)
    {
        if (isupper(password[i]))
        {
            has_upper = 1;
        }
        else if (isdigit(password[i]))
        {
            has_number = 1;
        }
        else if (ispunct(password[i]))
        {
            has_symbol = 1;
        }
    }

    if (has_upper && has_number && has_symbol)
    {
        strength++;
    }

    return strength;
}