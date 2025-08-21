//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <limits.h>

#define MAX_PASS_LEN 255

int main()
{
    char pass[MAX_PASS_LEN];
    int pass_len = 0;
    int strength = 0;
    int i, j, k, l, m;

    printf("Enter your password: ");
    pass_len = getpass(pass);

    if (pass_len > MAX_PASS_LEN)
    {
        printf("Error: Password too long.\n");
        return 1;
    }

    for (i = 0; i < pass_len; i++)
    {
        if (isupper(pass[i]))
            strength++;
        else if (islower(pass[i]))
            strength++;
        else if (isdigit(pass[i]))
            strength++;
        else if (ispunct(pass[i]))
            strength++;
    }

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
            printf("Password strength: Excellent\n");
            break;
        default:
            printf("Error: Invalid password strength.\n");
            break;
    }

    return 0;
}