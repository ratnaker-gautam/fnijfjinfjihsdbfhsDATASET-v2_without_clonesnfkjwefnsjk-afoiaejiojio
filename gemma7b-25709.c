//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: lively
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASS_LEN 255

int main()
{
    char pass[MAX_PASS_LEN];
    int pass_len = 0;
    int strength = 0;

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password: ");

    // Get the password from the user
    pass_len = getpass(pass);

    // Calculate the password strength
    strength = calculate_strength(pass);

    // Display the password strength
    printf("Your password strength is: ");

    switch (strength)
    {
        case 0:
            printf("Weak\n");
            break;
        case 1:
            printf("Moderate\n");
            break;
        case 2:
            printf("Strong\n");
            break;
        case 3:
            printf("Very Strong\n");
            break;
    }

    return 0;
}

int calculate_strength(char *pass)
{
    int strength = 0;
    int i = 0;

    // Check for the presence of uppercase letters
    for (i = 0; pass[i] != '\0'; i++)
    {
        if (pass[i] >= 'A' && pass[i] <= 'Z')
        {
            strength++;
        }
    }

    // Check for the presence of lowercase letters
    for (i = 0; pass[i] != '\0'; i++)
    {
        if (pass[i] >= 'a' && pass[i] <= 'z')
        {
            strength++;
        }
    }

    // Check for the presence of numbers
    for (i = 0; pass[i] != '\0'; i++)
    {
        if (pass[i] >= '0' && pass[i] <= '9')
        {
            strength++;
        }
    }

    // Check for the presence of special characters
    for (i = 0; pass[i] != '\0'; i++)
    {
        if (pass[i] >= '!' && pass[i] <= '~')
        {
            strength++;
        }
    }

    // Calculate the overall strength
    strength = strength * 2;

    return strength;
}