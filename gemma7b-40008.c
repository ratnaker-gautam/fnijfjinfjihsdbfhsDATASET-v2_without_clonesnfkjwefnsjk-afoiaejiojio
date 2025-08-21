//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 255

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    int password_length;
    int strength = 0;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    password_length = strlen(password);

    // Check password length
    if (password_length < 8)
    {
        strength -= 1;
    }

    // Check for uppercase letter
    if (!strchr(password, 'A'))
    {
        strength -= 1;
    }

    // Check for lowercase letter
    if (!strchr(password, 'a'))
    {
        strength -= 1;
    }

    // Check for number
    if (!strchr(password, '0') || !strchr(password, '9'))
    {
        strength -= 1;
    }

    // Check for special character
    if (!strchr(password, '$') && !strchr(password, '&') &&
        !strchr(password, '#') && !strchr(password, '*'))
    {
        strength -= 1;
    }

    // Print strength
    switch (strength)
    {
        case 5:
            printf("Your password is very strong.\n");
            break;
        case 4:
            printf("Your password is strong.\n");
            break;
        case 3:
            printf("Your password is acceptable.\n");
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