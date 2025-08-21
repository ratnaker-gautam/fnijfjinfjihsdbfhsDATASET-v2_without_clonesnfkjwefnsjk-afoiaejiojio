//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void check_password(char *pass)
{
    int strength = 0;

    // Minimum 6 characters
    if (strlen(pass) < 6)
    {
        strength = -1;
    }

    // Uppercase letters
    for (int i = 0; i < strlen(pass); i++)
    {
        if (pass[i] >= 'A' && pass[i] <= 'Z')
        {
            strength++;
        }
    }

    // Lowercase letters
    for (int i = 0; i < strlen(pass); i++)
    {
        if (pass[i] >= 'a' && pass[i] <= 'z')
        {
            strength++;
        }
    }

    // Numbers
    for (int i = 0; i < strlen(pass); i++)
    {
        if (pass[i] >= '0' && pass[i] <= '9')
        {
            strength++;
        }
    }

    // Special characters
    for (int i = 0; i < strlen(pass); i++)
    {
        if (pass[i] >= '!' && pass[i] <= '@')
        {
            strength++;
        }
    }

    // Length and complexity
    if (strength >= 3)
    {
        strength = 5;
    }

    switch (strength)
    {
        case -1:
            printf("Your password is too short!\n");
            break;
        case 0:
            printf("Your password is weak.\n");
            break;
        case 1:
            printf("Your password is acceptable.\n");
            break;
        case 2:
            printf("Your password is strong.\n");
            break;
        case 5:
            printf("Your password is very strong.\n");
            break;
    }
}

int main()
{
    char pass[255];

    printf("Enter your password: ");
    scanf("%s", pass);

    check_password(pass);

    return 0;
}