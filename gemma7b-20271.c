//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char password[256];
    printf("Enter a password: ");
    fgets(password, 256, stdin);

    int strength = password_strength(password);

    switch (strength)
    {
        case 0:
            printf("Your password is as weak as a kitten playing with a ball of yarn.\n");
            break;
        case 1:
            printf("Your password is as strong as a drunk squirrel on a tree.\n");
            break;
        case 2:
            printf("Your password is as secure as a locked chastity cage.\n");
            break;
        case 3:
            printf("Your password is as safe as Fort Knox.\n");
            break;
        case 4:
            printf("Your password is as unbreakable as a diamond.\n");
            break;
        default:
            printf("Error: Invalid password strength.\n");
            break;
    }

    return 0;
}

int password_strength(char *password)
{
    int length = strlen(password);
    int has_number = 0;
    int has_letter = 0;
    int has_special = 0;

    for (int i = 0; i < length; i++)
    {
        if (password[i] >= '0' && password[i] <= '9')
        {
            has_number = 1;
        }
        else if (password[i] >= 'a' && password[i] <= 'z')
        {
            has_letter = 1;
        }
        else if (password[i] >= 'A' && password[i] <= 'Z')
        {
            has_letter = 1;
        }
        else if (password[i] >= '!' && password[i] <= '~')
        {
            has_special = 1;
        }
    }

    if (has_number && has_letter && has_special)
    {
        return 4;
    }
    else if (has_number || has_letter || has_special)
    {
        return 2;
    }
    else
    {
        return 0;
    }
}