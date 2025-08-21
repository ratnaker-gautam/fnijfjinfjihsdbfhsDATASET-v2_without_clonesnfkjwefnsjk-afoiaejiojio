//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 1024

void main()
{
    char password[MAX_PASSWORD_LENGTH];
    int password_length;
    int strength = 0;

    printf("Welcome to the Ultimate Password Strength Checker!\n");
    printf("Please enter your password:** ");

    password_length = getpass(password, MAX_PASSWORD_LENGTH);

    // Check password length
    if (password_length < 8)
    {
        strength += 1;
    }

    // Check for uppercase letter
    for (int i = 0; i < password_length; i++)
    {
        if (isupper(password[i]))
        {
            strength += 2;
        }
    }

    // Check for lowercase letter
    for (int i = 0; i < password_length; i++)
    {
        if (islower(password[i]))
        {
            strength += 2;
        }
    }

    // Check for number
    for (int i = 0; i < password_length; i++)
    {
        if (isdigit(password[i]))
        {
            strength += 2;
        }
    }

    // Check for special character
    for (int i = 0; i < password_length; i++)
    {
        if (!isalnum(password[i]))
        {
            strength += 2;
        }
    }

    // Calculate password strength
    switch (strength)
    {
        case 0:
            printf("Your password is weak. Please try again.\n");
            break;
        case 1:
            printf("Your password is fair. It could be better.\n");
            break;
        case 2:
            printf("Your password is good. It meets most requirements.\n");
            break;
        case 3:
            printf("Your password is strong. It is difficult to crack.\n");
            break;
        default:
            printf("Your password is invalid. Please try again.\n");
            break;
    }

    return;
}