//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWD_LEN 255

int main()
{
    char passwd[MAX_PASSWD_LEN];
    char strength_indicator[10] = "Weak";

    printf("Enter a password: ");
    fgets(passwd, MAX_PASSWD_LEN, stdin);

    // Calculate password strength
    int strength = calculate_password_strength(passwd);

    // Update strength indicator
    switch (strength)
    {
        case 0:
            strength_indicator[0] = 'F';
            strength_indicator[1] = 'A';
            break;
        case 1:
            strength_indicator[0] = 'S';
            strength_indicator[1] = 'A';
            break;
        case 2:
            strength_indicator[0] = 'G';
            strength_indicator[1] = 'B';
            break;
        case 3:
            strength_indicator[0] = 'V';
            strength_indicator[1] = 'C';
            break;
        case 4:
            strength_indicator[0] = 'A';
            strength_indicator[1] = 'D';
            break;
        case 5:
            strength_indicator[0] = 'A';
            strength_indicator[1] = 'E';
            break;
    }

    // Print strength indicator
    printf("Password strength: %s\n", strength_indicator);

    return 0;
}

int calculate_password_strength(char *passwd)
{
    int strength = 0;
    int min_length = 8;
    int has_upper = 0;
    int has_number = 0;
    int has_symbol = 0;

    // Check for minimum length
    if (strlen(passwd) >= min_length)
    {
        strength++;
    }

    // Check for uppercase letter
    for (int i = 0; i < strlen(passwd); i++)
    {
        if (passwd[i] >= 'A' && passwd[i] <= 'Z')
        {
            has_upper = 1;
        }
    }

    // Check for number
    for (int i = 0; i < strlen(passwd); i++)
    {
        if (passwd[i] >= '0' && passwd[i] <= '9')
        {
            has_number = 1;
        }
    }

    // Check for symbol
    for (int i = 0; i < strlen(passwd); i++)
    {
        if (passwd[i] >= '!' && passwd[i] <= '~')
        {
            has_symbol = 1;
        }
    }

    // Calculate strength
    strength += has_upper + has_number + has_symbol;

    return strength;
}