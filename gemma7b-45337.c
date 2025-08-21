//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_PASSWD_LENGTH 1024

int main()
{
    char passwd[MAX_PASSWD_LENGTH];
    int i, strength = 0;

    printf("Enter a password: ");
    fgets(passwd, MAX_PASSWD_LENGTH, stdin);

    // Check password length
    if (strlen(passwd) < 8)
    {
        strength -= 1;
        printf("Password too short!\n");
    }

    // Check for uppercase letter
    for (i = 0; i < strlen(passwd); i++)
    {
        if (isupper(passwd[i]))
        {
            strength++;
        }
    }

    // Check for lowercase letter
    for (i = 0; i < strlen(passwd); i++)
    {
        if (islower(passwd[i]))
        {
            strength++;
        }
    }

    // Check for number
    for (i = 0; i < strlen(passwd); i++)
    {
        if (isdigit(passwd[i]))
        {
            strength++;
        }
    }

    // Check for symbol
    for (i = 0; i < strlen(passwd); i++)
    {
        if (!isalnum(passwd[i]))
        {
            strength++;
        }
    }

    switch (strength)
    {
        case 0:
            printf("Password is weak.\n");
            break;
        case 1:
            printf("Password is fair.\n");
            break;
        case 2:
            printf("Password is good.\n");
            break;
        case 3:
            printf("Password is strong.\n");
            break;
        case 4:
            printf("Password is very strong.\n");
            break;
    }

    return 0;
}