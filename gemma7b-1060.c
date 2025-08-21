//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <pwd.h>

#define MAX_PASSWD_LEN 255

int main()
{
    char passwd[MAX_PASSWD_LEN];
    int i, strength = 0, hasUppercase = 0, hasLowercase = 0, hasNumbers = 0, hasSymbols = 0;

    printf("Enter your password: ");
    fgets(passwd, MAX_PASSWD_LEN, stdin);

    // Check for uppercase letter
    for (i = 0; passwd[i] != '\0'; i++)
    {
        if (passwd[i] >= 'A' && passwd[i] <= 'Z')
        {
            hasUppercase = 1;
        }
    }

    // Check for lowercase letter
    for (i = 0; passwd[i] != '\0'; i++)
    {
        if (passwd[i] >= 'a' && passwd[i] <= 'z')
        {
            hasLowercase = 1;
        }
    }

    // Check for numbers
    for (i = 0; passwd[i] != '\0'; i++)
    {
        if (passwd[i] >= '0' && passwd[i] <= '9')
        {
            hasNumbers = 1;
        }
    }

    // Check for symbols
    for (i = 0; passwd[i] != '\0'; i++)
    {
        if (passwd[i] >= '!' && passwd[i] <= '~')
        {
            hasSymbols = 1;
        }
    }

    // Calculate password strength
    strength = hasUppercase + hasLowercase + hasNumbers + hasSymbols;

    // Print password strength
    switch (strength)
    {
        case 0:
            printf("Password strength: Weak\n");
            break;
        case 1:
            printf("Password strength: Moderate\n");
            break;
        case 2:
            printf("Password strength: Good\n");
            break;
        case 3:
            printf("Password strength: Strong\n");
            break;
        case 4:
            printf("Password strength: Excellent\n");
            break;
    }

    return 0;
}