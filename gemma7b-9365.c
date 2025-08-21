//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWD_LEN 1024

int main()
{
    char passwd[MAX_PASSWD_LEN];
    int i, strength = 0, min_length = 0, has_upper = 0, has_number = 0, has_symbol = 0;

    printf("Enter your password: ");
    fgets(passwd, MAX_PASSWD_LEN, stdin);

    // Check password length
    if (strlen(passwd) >= min_length)
    {
        strength++;
    }

    // Check for uppercase letter
    for (i = 0; i < strlen(passwd); i++)
    {
        if (passwd[i] >= 'A' && passwd[i] <= 'Z')
        {
            has_upper = 1;
            strength++;
        }
    }

    // Check for number
    for (i = 0; i < strlen(passwd); i++)
    {
        if (passwd[i] >= '0' && passwd[i] <= '9')
        {
            has_number = 1;
            strength++;
        }
    }

    // Check for symbol
    for (i = 0; i < strlen(passwd); i++)
    {
        if (passwd[i] >= '!' && passwd[i] <= '~')
        {
            has_symbol = 1;
            strength++;
        }
    }

    // Print strength
    switch (strength)
    {
        case 0:
            printf("Password strength: Weak\n");
            break;
        case 1:
            printf("Password strength: Moderate\n");
            break;
        case 2:
            printf("Password strength: Good\n");
            break;
        case 3:
            printf("Password strength: Strong\n");
            break;
        default:
            printf("Error\n");
            break;
    }

    // Check if password meets all requirements
    if (has_upper && has_number && has_symbol)
    {
        printf("Password meets all requirements.\n");
    }
    else
    {
        printf("Password does not meet all requirements.\n");
    }

    return 0;
}