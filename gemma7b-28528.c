//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWORD_LENGTH 255

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    int password_length = 0;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    password_length = strlen(password);

    if (password_length < 8)
    {
        printf("Error: Password is too short.\n");
    }
    else if (password_length > MAX_PASSWORD_LENGTH)
    {
        printf("Error: Password is too long.\n");
    }
    else
    {
        int strong = 0;
        int has_number = 0;
        int has_letter = 0;

        for (int i = 0; i < password_length; i++)
        {
            if (password[i] >= 'a' && password[i] <= 'z')
            {
                has_letter = 1;
            }
            else if (password[i] >= 'A' && password[i] <= 'Z')
            {
                has_letter = 1;
            }
            else if (password[i] >= '0' && password[i] <= '9')
            {
                has_number = 1;
            }
        }

        if (has_letter && has_number)
        {
            strong = 1;
        }

        if (strong)
        {
            printf("Password is strong.\n");
        }
        else
        {
            printf("Password is not strong.\n");
        }
    }

    return 0;
}