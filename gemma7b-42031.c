//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWD_LENGTH 255

int main()
{
    char passwd[MAX_PASSWD_LENGTH];
    int password_length;
    int strength;

    printf("Enter a password: ");
    fgets(passwd, MAX_PASSWD_LENGTH, stdin);

    // Calculate password length
    password_length = strlen(passwd);

    // Check password strength
    strength = check_password_strength(passwd);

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
            printf("Password strength: Strong\n");
            break;
        case 3:
            printf("Password strength: Very Strong\n");
            break;
    }

    return 0;
}

int check_password_strength(char *passwd)
{
    int strength = 0;
    int has_upper = 0;
    int has_lower = 0;
    int has_number = 0;
    int has_symbol = 0;

    // Check for uppercase letter
    for (int i = 0; passwd[i] != '\0'; i++)
    {
        if (passwd[i] >= 'A' && passwd[i] <= 'Z')
        {
            has_upper = 1;
        }
    }

    // Check for lowercase letter
    for (int i = 0; passwd[i] != '\0'; i++)
    {
        if (passwd[i] >= 'a' && passwd[i] <= 'z')
        {
            has_lower = 1;
        }
    }

    // Check for number
    for (int i = 0; passwd[i] != '\0'; i++)
    {
        if (passwd[i] >= '0' && passwd[i] <= '9')
        {
            has_number = 1;
        }
    }

    // Check for symbol
    for (int i = 0; passwd[i] != '\0'; i++)
    {
        if (passwd[i] >= '!' && passwd[i] <= '~')
        {
            has_symbol = 1;
        }
    }

    // Calculate strength based on number of criteria met
    if (has_upper && has_lower && has_number)
    {
        strength = 3;
    }
    else if (has_upper || has_lower || has_number)
    {
        strength = 2;
    }
    else if (has_upper || has_lower)
    {
        strength = 1;
    }

    return strength;
}