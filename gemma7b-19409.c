//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define PASSWORD_LENGTH 20

char password_strength(char *password)
{
    int i, strength = 0;
    char lower, upper, number, special;

    lower = 0;
    upper = 0;
    number = 0;
    special = 0;

    for (i = 0; password[i] != '\0'; i++)
    {
        if (password[i] >= 'a' && password[i] <= 'z')
            lower = 1;
        else if (password[i] >= 'A' && password[i] <= 'Z')
            upper = 1;
        else if (password[i] >= '0' && password[i] <= '9')
            number = 1;
        else if (password[i] >= '!' && password[i] <= '~')
            special = 1;
    }

    strength = (lower && upper && number && special) ? 5 : 0;

    return (char)strength;
}

int main()
{
    char password[PASSWORD_LENGTH];

    printf("Enter your password: ");
    fgets(password, PASSWORD_LENGTH, stdin);

    char strength = password_strength(password);

    switch (strength)
    {
        case 5:
            printf("Your password is very strong!\n");
            break;
        case 4:
            printf("Your password is strong.\n");
            break;
        case 3:
            printf("Your password is moderately strong.\n");
            break;
        case 2:
            printf("Your password is weak.\n");
            break;
        case 1:
            printf("Your password is very weak.\n");
            break;
        default:
            printf("Error.\n");
            break;
    }

    return 0;
}