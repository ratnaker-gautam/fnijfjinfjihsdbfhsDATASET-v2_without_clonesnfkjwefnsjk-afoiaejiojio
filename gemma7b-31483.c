//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <time.h>

#define MAX_PASSWORD_LENGTH 128

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    int password_strength = strength(password);

    switch (password_strength)
    {
        case 0:
            printf("Your password is extremely weak. Please use a stronger password.\n");
            break;
        case 1:
            printf("Your password is weak. Please use a stronger password.\n");
            break;
        case 2:
            printf("Your password is moderate. It could be stronger.\n");
            break;
        case 3:
            printf("Your password is strong. It is difficult to crack.\n");
            break;
        case 4:
            printf("Your password is very strong. It is highly resistant to cracking.\n");
            break;
    }

    return 0;
}

int strength(char *password)
{
    int strength = 0;

    if (strlen(password) >= 8)
    {
        strength++;
    }

    if (hasUppercase(password))
    {
        strength++;
    }

    if (hasLowercase(password))
    {
        strength++;
    }

    if (hasNumbers(password))
    {
        strength++;
    }

    if (hasSpecialCharacters(password))
    {
        strength++;
    }

    return strength;
}

int hasUppercase(char *password)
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

int hasLowercase(char *password)
{
    for (int i = 0; password[i] != '\0'; i++)
    {
        if (password[i] >= 'a' && password[i] <= 'z')
        {
            return 1;
        }
    }

    return 0;
}

int hasNumbers(char *password)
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

int hasSpecialCharacters(char *password)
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