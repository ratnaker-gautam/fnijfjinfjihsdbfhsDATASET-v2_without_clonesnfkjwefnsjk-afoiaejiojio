//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char password[100];
    printf("Enter your password: ");
    fgets(password, 100, stdin);

    int strength = check_password_strength(password);

    switch (strength)
    {
        case 0:
            printf("Your password is as weak as a baby's pacifier.\n");
            break;
        case 1:
            printf("Your password is as strong as a squirrel's nuts.\n");
            break;
        case 2:
            printf("Your password is as secure as a locked chastity cage.\n");
            break;
        case 3:
            printf("Your password is as powerful as a dragon's breath.\n");
            break;
        case 4:
            printf("Your password is as unbreakable as a diamond.\n");
            break;
    }

    return 0;
}

int check_password_strength(char *password)
{
    int strength = 0;

    if (strlen(password) >= 8)
    {
        strength++;
    }

    if (has_upper_case(password))
    {
        strength++;
    }

    if (has_number(password))
    {
        strength++;
    }

    if (has_symbol(password))
    {
        strength++;
    }

    return strength;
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

int has_symbol(char *password)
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