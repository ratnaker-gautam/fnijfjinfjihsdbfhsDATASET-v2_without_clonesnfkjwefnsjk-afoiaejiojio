//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWD_LEN 255

int main()
{
    char passwd[MAX_PASSWD_LEN];
    int strength = 0;

    printf("Welcome to the Last Hope Password Checker!\n");
    printf("Please enter your password: ");

    fgets(passwd, MAX_PASSWD_LEN, stdin);
    passwd[strcspn(passwd, "\n")] = '\0';

    // Check for minimum length
    if (strlen(passwd) < 8)
    {
        strength = -1;
        printf("Error: Password must be at least 8 characters long.\n");
    }

    // Check for uppercase letter
    if (!strchr(passwd, 'A'))
    {
        strength = -1;
        printf("Error: Password must contain an uppercase letter.\n");
    }

    // Check for lowercase letter
    if (!strchr(passwd, 'a'))
    {
        strength = -1;
        printf("Error: Password must contain a lowercase letter.\n");
    }

    // Check for number
    if (!strchr(passwd, '0') || !strchr(passwd, '9'))
    {
        strength = -1;
        printf("Error: Password must contain a number.\n");
    }

    // Check for special character
    if (!strchr(passwd, '$') && !strchr(passwd, '%') && !strchr(passwd, '&') && !strchr(passwd, '*'))
    {
        strength = -1;
        printf("Error: Password must contain a special character.\n");
    }

    // Calculate strength
    if (strength == 0)
    {
        printf("Your password is strong.\n");
    }
    else
    {
        printf("Your password is weak. Please choose a stronger password.\n");
    }

    return 0;
}