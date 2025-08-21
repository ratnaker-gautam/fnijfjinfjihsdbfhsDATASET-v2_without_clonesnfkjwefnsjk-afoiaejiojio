//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PASSWD_LEN 255

int main()
{
    char passwd[MAX_PASSWD_LEN];
    int strength = 0;

    printf("Enter a password: ");
    fgets(passwd, MAX_PASSWD_LEN, stdin);

    // Check for minimum length
    if (strlen(passwd) < 8)
    {
        strength = strength - 1;
        printf("Password too short, must be at least 8 characters.\n");
    }

    // Check for uppercase letter
    if (!strchr(passwd, 'A'))
    {
        strength = strength - 1;
        printf("Password lacks uppercase letter.\n");
    }

    // Check for lowercase letter
    if (!strchr(passwd, 'a'))
    {
        strength = strength - 1;
        printf("Password lacks lowercase letter.\n");
    }

    // Check for number
    if (!strchr(passwd, '0') || !strchr(passwd, '9'))
    {
        strength = strength - 1;
        printf("Password lacks number.\n");
    }

    // Check for symbol
    if (!strchr(passwd, '!'))
    {
        strength = strength - 1;
        printf("Password lacks symbol.\n");
    }

    // Calculate strength
    strength = strength * 2;

    // Print strength
    printf("Password strength: %d/%d\n", strength, MAX_PASSWD_LEN);

    return 0;
}