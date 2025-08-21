//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define PASSWORD_LENGTH 16

int main()
{
    char password[PASSWORD_LENGTH];
    char strength[10] = "Weak";

    printf("Enter a password: ");
    fgets(password, PASSWORD_LENGTH, stdin);

    // Check password strength
    if (strlen(password) >= 8)
    {
        strength[0] = 'S';
    }
    if (hasUppercase(password))
    {
        strength[1] = 'S';
    }
    if (hasNumber(password))
    {
        strength[2] = 'S';
    }
    if (hasSymbol(password))
    {
        strength[3] = 'S';
    }

    // Print password strength
    printf("Password strength: %s\n", strength);

    return 0;
}

int hasUppercase(char *password)
{
    for (int i = 0; i < strlen(password); i++)
    {
        if (isupper(password[i]))
        {
            return 1;
        }
    }

    return 0;
}

int hasNumber(char *password)
{
    for (int i = 0; i < strlen(password); i++)
    {
        if (isdigit(password[i]))
        {
            return 1;
        }
    }

    return 0;
}

int hasSymbol(char *password)
{
    for (int i = 0; i < strlen(password); i++)
    {
        if (!isalnum(password[i]))
        {
            return 1;
        }
    }

    return 0;
}