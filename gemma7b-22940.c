//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: brave
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PASS_LEN 1024

int main()
{
    char pass[MAX_PASS_LEN];
    char msg[MAX_PASS_LEN];

    printf("Enter password: ");
    fgets(pass, MAX_PASS_LEN, stdin);

    // Check password strength
    int strength = check_password_strength(pass);

    switch (strength)
    {
        case 0:
            strcpy(msg, "Password is too weak. Please use at least 8 characters and include numbers and symbols.");
            break;
        case 1:
            strcpy(msg, "Password is weak. Please use more characters and include numbers or symbols.");
            break;
        case 2:
            strcpy(msg, "Password is medium. It is acceptable, but could be stronger.");
            break;
        case 3:
            strcpy(msg, "Password is strong. It meets all requirements.");
            break;
        default:
            strcpy(msg, "Error occurred.");
            break;
    }

    // Print password strength message
    printf("Password strength: %s\n", msg);

    return 0;
}

int check_password_strength(char *pass)
{
    int len = strlen(pass);
    int has_num = 0;
    int has_sym = 0;
    int has_upper = 0;
    int strength = 0;

    // Check for numbers
    for (int i = 0; i < len; i++)
    {
        if (pass[i] >= '0' && pass[i] <= '9')
        {
            has_num = 1;
        }
    }

    // Check for symbols
    for (int i = 0; i < len; i++)
    {
        if (pass[i] >= '!' && pass[i] <= '~')
        {
            has_sym = 1;
        }
    }

    // Check for upper case letters
    for (int i = 0; i < len; i++)
    {
        if (pass[i] >= 'A' && pass[i] <= 'Z')
        {
            has_upper = 1;
        }
    }

    // Calculate password strength
    if (has_num && has_sym && has_upper)
    {
        strength = 3;
    }
    else if (has_num || has_sym || has_upper)
    {
        strength = 2;
    }
    else
    {
        strength = 0;
    }

    return strength;
}